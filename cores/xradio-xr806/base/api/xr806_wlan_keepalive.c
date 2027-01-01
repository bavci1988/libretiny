/* Copyright (c) bavci1988 2026-12-02. */

#include <libretiny.h>
#include <sdk_private.h>

#ifdef LT_XR806_WLAN_KEEPALIVE

#include <xr806_pm.h>
#include <xr806_wlan_keepalive.h>

#include "common/framework/net_ctrl.h"
#include "driver/chip/hal_util.h"
#include "driver/chip/hal_wakeup.h"
#include "image/image.h"
#include "kernel/os/os_thread.h"
#include "kernel/os/os_timer.h"
#include "lwip/api.h"
#include "lwip/etharp.h"
#include "lwip/netif.h"
#include "lwip/priv/sockets_priv.h"
#include "lwip/priv/tcp_priv.h"
#include "lwip/priv/tcpip_priv.h"
#include "lwip/sockets.h"
#include "lwip/tcp.h"
#include "net/wlan/wlan.h"
#include "net/wlan/wlan_ext_req.h"

#include <string.h>

static uint32_t uptime_ms(void) {
	return (uint32_t)(xr806_uptime_us() / 1000);
}

// ---- WLAN core and driver ----

// Vendor WLAN driver (libxrwireless.a). xr_drv_common is the driver's xradio_common instance.
extern char xr_drv_common[];
int xr_msg_mib_read(void *hw_priv, uint16_t mib_id, void *buf, size_t buf_size, size_t arg_size);

bool xr806_wlan_driver_failed(void) {
	// bh_error, set with "fatal error occured"
	return *(volatile int *)(xr_drv_common + 0x1E4) != 0;
}

bool xr806_wlan_driver_stay_awake(void) {
	// The firmware's report of buffered broadcast frames after a DTIM beacon starts this timer for the DTIM period
	// times the beacon interval plus 20 ms; xr_wlan_suspend() refuses the suspend while it runs.
	return OS_TimerIsActive((OS_Timer_t *)(xr_drv_common + 0x1C0)) != 0;
}

// After a hang ("Device cannot wakeup") the driver sets bh_error, takes the link down and starts a task that deletes
// and recreates its interface state; requests in that window fault the CPU. bh_error is cleared again early in that
// recovery, so the link state is checked too: it stays down until the station has joined again.
bool xr806_wlan_unusable(void) {
	struct netif *nif = wlan_netif_get(WLAN_MODE_STA);
	return xr806_wlan_driver_failed() || nif == NULL || !netif_is_link_up(nif);
}

int xr806_wlan_read_words(uint32_t address, uint32_t *words, uint32_t count) {
	// The stock firmware's register debug request (MIB 9, as used by DBG_BH_FW_RW_REGS): {u16 flag, u16 size,
	// u32 address[16]}, flag bit 0 clear for a read; the firmware returns the values in place of the addresses.
	struct {
		uint16_t flag;
		uint16_t size;
		uint32_t value[16];
	} request;

	if (count == 0 || count > 16)
		return -1;
	memset(&request, 0, sizeof(request));
	request.size = (uint16_t)(4 + 4 * count);
	for (uint32_t i = 0; i < count; ++i)
		request.value[i] = address + 4 * i;
	int err = xr_msg_mib_read(xr_drv_common, 9, &request, sizeof(request), request.size);
	if (err == 0)
		memcpy(words, request.value, 4 * count);
	return err;
}

// The WLAN core's power domain (SYS3) as seen from the CPU's power control block. Used only around a hang, so the
// code stays in flash and leaves the RAM to the heap.
#define WLAN_POWER_FLASH		__attribute__((noinline, section(".xip_text.wlan_power")))
#define POWER_SYS3_CTRL			(*(volatile uint32_t *)0x40040090) // bit 0 clear: domain held in reset
#define POWER_SYS3_STATUS		(*(volatile uint32_t *)0x40040094) // bit 0: alive
#define POWER_WLAN_HIF_OVERRIDE (*(volatile uint32_t *)0x4004021C) // bit 1: hold CPU, bit 2: wake
#define HIF_HOLD_CPU			0x2
#define HIF_WAKE				0x4

static bool wlan_alive(void) {
	return (POWER_SYS3_STATUS & 1) != 0;
}

WLAN_POWER_FLASH static bool wait_alive(uint32_t ms) {
	for (uint32_t i = 0; i < ms && !wlan_alive(); ++i)
		HAL_UDelay(1000);
	return wlan_alive();
}

WLAN_POWER_FLASH uint8_t xr806_wlan_revive_domain(void) {
	if (wlan_alive())
		return 0;
	POWER_WLAN_HIF_OVERRIDE = POWER_WLAN_HIF_OVERRIDE | HIF_WAKE;
	if (wait_alive(300))
		return 1;
	// Take the domain through its reset, as the driver does when it starts the WLAN
	POWER_WLAN_HIF_OVERRIDE = POWER_WLAN_HIF_OVERRIDE | HIF_HOLD_CPU;
	POWER_SYS3_CTRL			= POWER_SYS3_CTRL & ~0x1U;
	HAL_UDelay(2000);
	POWER_SYS3_CTRL			= POWER_SYS3_CTRL | 0x1U;
	bool alive				= wait_alive(300);
	POWER_WLAN_HIF_OVERRIDE = POWER_WLAN_HIF_OVERRIDE & ~HIF_HOLD_CPU;
	return alive ? 2 : 3;
}

// ---- Firmware ----

// The changed firmware, linked by the family builder into XIP flash
extern const uint8_t xr806_wlan_fw_keepalive[];
extern const uint8_t xr806_wlan_fw_keepalive_end[];

// Image section of wlan_fw.bin (project/image_cfg/image.cfg)
#define WLAN_FW_SECTION_ID	  0xA5F95A06
#define OSCILLATOR_WAIT_TICKS 48 // about 1.5 ms; below the WLAN firmware's 2 ms
// Read back from the running WLAN core: the receive hook of the function table no longer points at the vendor
// keepalive, and the sleep module's record starts with its magic word, which module_init writes (sleep.c). The
// firmware's initialisation code (below 0x09001884) cannot be used: the core reuses that memory after its start.
#define RECEIVE_HOOK_ADDRESS  0xFFF0072C
#define RECEIVE_HOOK_STOCK	  0x0900A013
#define MODULE_RECORD_ADDRESS 0x0900BEA8
#define MODULE_RECORD_MAGIC	  0x31504C53

// Initialised data, so it holds before the SDK loads the WLAN firmware at platform start
#ifdef LT_XR806_WLAN_FW_AT_BOOT
static volatile bool serve_patched = true;
#else
static volatile bool serve_patched = false;
#endif
static volatile uint32_t served_bytes = 0;

uint32_t __real_image_rw(uint32_t id, image_seg_t seg, uint32_t offset, void *buf, uint32_t size, int do_write);

// The driver reads the WLAN firmware with image_rw() (from wlan_bin_read(), which calls itself inside the vendor
// library and so cannot be wrapped) and expects exactly the body size of the section header, which can be larger
// than the file. So the flash is read as usual and the changed bytes, same length as the stock file, are laid over
// it; padding and return value stay those of the flash.
uint32_t __wrap_image_rw(uint32_t id, image_seg_t seg, uint32_t offset, void *buf, uint32_t size, int do_write) {
	uint32_t result = __real_image_rw(id, seg, offset, buf, size, do_write);
	if (do_write || seg != IMAGE_SEG_BODY || id != WLAN_FW_SECTION_ID)
		return result;
	if (offset == 0) {
		// The WLAN core's 32 kHz clock must come from the calibration unit: on the raw RC clock the core does not
		// wake by its own timer in standby. The power control registers keep their values across a restart, and the
		// driver reports the clock to the core right after this firmware read.
		volatile uint32_t *clock_32k	   = (volatile uint32_t *)0x4004023C;
		volatile uint32_t *rc_measurement  = (volatile uint32_t *)0x40040010;
		volatile uint32_t *power_config	   = (volatile uint32_t *)0x40040074;
		volatile uint32_t *oscillator_wait = (volatile uint32_t *)0x400400A8;
		*clock_32k						   = *clock_32k | (1U << 3);
		*rc_measurement					   = *rc_measurement & ~1U;
		// Bits 6-7: the calibration starts when the CPU and the WLAN core both sleep (SDK setting)
		*power_config = (*power_config & ~(3U << 6)) | (2U << 6);
		// Time the power control waits for the crystal oscillator, in ticks of the 32 kHz clock (SDK: 16). The WLAN
		// core now and then does not come back from its sleep while the CPU sleeps; the WLAN firmware's own wait is
		// raised with it (sleep.c, sleep_set_timing).
		if ((*oscillator_wait & 0x3FFU) < OSCILLATOR_WAIT_TICKS)
			*oscillator_wait = OSCILLATOR_WAIT_TICKS;
	}
	if (!serve_patched)
		return result;
	uint32_t total = xr806_wlan_fw_patched_size();
	if (offset < total) {
		uint32_t count = MIN(result, total - offset);
		memcpy(buf, xr806_wlan_fw_keepalive + offset, count);
		served_bytes = served_bytes + count;
	}
	return result;
}

void xr806_wlan_fw_serve_patched(bool patched) {
	serve_patched = patched;
}

uint32_t xr806_wlan_fw_patched_size(void) {
	return (uint32_t)(xr806_wlan_fw_keepalive_end - xr806_wlan_fw_keepalive);
}

uint32_t xr806_wlan_fw_served_bytes(void) {
	return served_bytes;
}

void xr806_wlan_restart(void) {
	served_bytes = 0;
	net_sys_onoff(0);
	net_sys_onoff(1);
}

bool xr806_wlan_fw_patched_running(void) {
	uint32_t hook  = 0;
	uint32_t magic = 0;
	int hook_err   = xr806_wlan_read_words(RECEIVE_HOOK_ADDRESS, &hook, 1);
	int magic_err  = xr806_wlan_read_words(MODULE_RECORD_ADDRESS, &magic, 1);
	if (hook_err == 0 && magic_err == 0 && (hook >> 24) == 0x09 && hook != RECEIVE_HOOK_STOCK &&
		magic == MODULE_RECORD_MAGIC)
		return true;
	LT_W(
		"WLAN firmware check: receive hook %08lX (read %d), module record %08lX (read %d)",
		(unsigned long)hook,
		hook_err,
		(unsigned long)magic,
		magic_err
	);
	return false;
}

// ---- Frames written by the application ----

// While a capture is open, what the calling task writes is kept here instead of going out
static struct {
	OS_ThreadHandle_t task;
	int fd;
	uint16_t len;
	bool overflow;
	uint8_t data[XR806_KEEPALIVE_FRAME_BYTES];
} capture = {.task = NULL, .fd = -1};

static volatile uint32_t last_write_ms = 0;

static bool capturing_here(void) {
	return capture.task != NULL && capture.task == OS_ThreadGetCurrentHandle();
}

// Keeps the bytes of the first socket written to during the capture; reports them all as sent
static ssize_t capture_write(int fd, const void *data, size_t size) {
	if (capture.fd < 0)
		capture.fd = fd;
	if (fd != capture.fd || capture.len + size > sizeof(capture.data)) {
		capture.overflow = true;
	} else {
		memcpy(capture.data + capture.len, data, size);
		capture.len += size;
	}
	return (ssize_t)size;
}

ssize_t __real_lwip_write(int s, const void *data, size_t size);
ssize_t __real_lwip_writev(int s, const struct iovec *iov, int iovcnt);

ssize_t __wrap_lwip_write(int s, const void *data, size_t size) {
	if (capturing_here())
		return capture_write(s, data, size);
	// Only bytes that were really written refresh the peer's idle timer
	ssize_t written = __real_lwip_write(s, data, size);
	if (written > 0)
		last_write_ms = uptime_ms();
	return written;
}

ssize_t __wrap_lwip_writev(int s, const struct iovec *iov, int iovcnt) {
	if (!capturing_here()) {
		ssize_t written = __real_lwip_writev(s, iov, iovcnt);
		if (written > 0)
			last_write_ms = uptime_ms();
		return written;
	}
	ssize_t total = 0;
	for (int i = 0; i < iovcnt; ++i)
		total += capture_write(s, iov[i].iov_base, iov[i].iov_len);
	return total;
}

void xr806_tcp_capture_begin(void) {
	capture.fd		 = -1;
	capture.len		 = 0;
	capture.overflow = false;
	capture.task	 = OS_ThreadGetCurrentHandle();
}

const uint8_t *xr806_tcp_capture_end(int *fd, uint16_t *len) {
	capture.task = NULL;
	if (fd != NULL)
		*fd = capture.fd;
	if (len != NULL)
		*len = capture.len;
	return capture.overflow ? NULL : capture.data;
}

uint16_t xr806_tcp_capture_len(void) {
	return capture.len;
}

bool xr806_tcp_capture_overflow(void) {
	return capture.overflow;
}

const uint8_t *xr806_tcp_captured(void) {
	return capture.data;
}

ssize_t xr806_tcp_write(int fd, const void *data, size_t size) {
	ssize_t written = __real_lwip_write(fd, data, size);
	if (written > 0)
		last_write_ms = uptime_ms();
	return written;
}

uint32_t xr806_tcp_last_write_ms(void) {
	return last_write_ms;
}

// ---- The TCP connection ----

static void put_ip4(uint8_t out[4], const ip4_addr_t *addr) {
	memcpy(out, &addr->addr, 4);
}

struct read_call {
	struct tcpip_api_call_data base;
	struct lwip_sock *sock;
	struct xr806_offload_tcp *out;
	int result;
};

// Runs in the tcpip thread, which owns the PCB and the ARP table
static err_t do_read_tcp(struct tcpip_api_call_data *call) {
	struct read_call *read		  = (struct read_call *)call;
	struct xr806_offload_tcp *out = read->out;
	struct netif *nif			  = wlan_netif_get(WLAN_MODE_STA);
	const struct tcp_pcb *pcb	  = read->sock->conn != NULL ? read->sock->conn->pcb.tcp : NULL;
	read->result				  = -1;
	if (pcb == NULL)
		return ERR_OK;
	read->result = -2;
	if (nif == NULL || !IP_IS_V4(&pcb->remote_ip) || ip4_addr_isany_val(*netif_ip4_addr(nif)))
		return ERR_OK;

	memset(out, 0, sizeof(*out));
	out->snd_nxt	 = pcb->snd_nxt;
	out->rcv_nxt	 = pcb->rcv_nxt;
	out->local_port	 = pcb->local_port;
	out->remote_port = pcb->remote_port;
	out->established = pcb->state == ESTABLISHED && pcb->unsent == NULL && pcb->unacked == NULL;
	put_ip4(out->local_ip, netif_ip4_addr(nif));
	const ip4_addr_t *remote = ip_2_ip4(&pcb->remote_ip);
	put_ip4(out->remote_ip, remote);

	ip4_addr_t next_hop;
	if (ip4_addr_netcmp(remote, netif_ip4_addr(nif), netif_ip4_netmask(nif))) {
		ip4_addr_copy(next_hop, *remote);
	} else {
		ip4_addr_copy(next_hop, *netif_ip4_gw(nif));
	}
	struct eth_addr *mac	= NULL;
	const ip4_addr_t *found = NULL;
	read->result			= -3;
	if (etharp_find_addr(nif, &next_hop, &mac, &found) < 0 || mac == NULL)
		return ERR_OK;
	memcpy(out->next_hop_mac, mac->addr, sizeof(out->next_hop_mac));
	read->result = 0;
	return ERR_OK;
}

int xr806_offload_read_tcp(int fd, struct xr806_offload_tcp *out) {
	struct lwip_sock *sock = lwip_socket_dbg_get_socket(fd);
	if (sock == NULL || sock->conn == NULL || NETCONNTYPE_GROUP(sock->conn->type) != NETCONN_TCP)
		return -1;
	struct read_call call;
	memset(&call, 0, sizeof(call));
	call.sock	= sock;
	call.out	= out;
	call.result = -1;
	if (tcpip_api_call(do_read_tcp, &call.base) != ERR_OK)
		return -1;
	return call.result;
}

struct advance_call {
	struct tcpip_api_call_data base;
	struct lwip_sock *sock;
	uint32_t bytes;
	int result;
};

static err_t do_advance(struct tcpip_api_call_data *call) {
	struct advance_call *advance = (struct advance_call *)call;
	// The PCB is looked up here, in the tcpip thread: a reset from the peer may have freed the one seen before
	struct tcp_pcb *pcb = advance->sock->conn != NULL ? advance->sock->conn->pcb.tcp : NULL;
	if (pcb == NULL || pcb->state != ESTABLISHED) {
		advance->result = -1;
	} else if (pcb->unsent != NULL || pcb->unacked != NULL) {
		advance->result = -2;
	} else {
		pcb->snd_nxt += advance->bytes;
		pcb->snd_lbb += advance->bytes;
		pcb->lastack += advance->bytes;
		pcb->snd_wl2	= pcb->lastack;
		advance->result = 0;
	}
	return ERR_OK;
}

int xr806_offload_advance(int fd, uint32_t bytes) {
	struct lwip_sock *sock = lwip_socket_dbg_get_socket(fd);
	if (sock == NULL || sock->conn == NULL || NETCONNTYPE_GROUP(sock->conn->type) != NETCONN_TCP)
		return -1;
	struct advance_call call;
	memset(&call, 0, sizeof(call));
	call.sock	= sock;
	call.bytes	= bytes;
	call.result = -1;
	if (tcpip_api_call(do_advance, &call.base) != ERR_OK)
		return -1;
	return call.result;
}

// ---- Keepalive in the WLAN firmware ----

// The keepalive module of the WLAN firmware (keepalive.c) sends the frames from one block in its data, back to
// back. The CPU writes them through the WLAN RAM window and reads the module's state there; the addresses are fixed
// by tools/xr806_wlan_fw.
#define KEEPALIVE_ADDRESS  0x0900BB8C
#define FRAMES_ADDRESS	   (KEEPALIVE_ADDRESS + 0x3C)
#define FRAMES_APP_ADDRESS (0x6800C000 + (FRAMES_ADDRESS - 0x09000000))
// Run-time state: sequence, acknowledgement, IP ID, and a word with the retry count (byte 0) and the
// frame-in-flight flag (byte 1)
#define STATE_ADDRESS	   (KEEPALIVE_ADDRESS + 4)
#define STATE_WORDS		   4
#define SERVER			   0
#define IP_ID_INIT		   1
#define TX_TIMEOUT_S	   5
#define TX_RETRIES		   3
#define PROTOCOL_TCP	   0x01

// The firmware commands take large structures; keep them off the caller's stack
static union {
	wlan_ext_p2p_svr_set_t svr;
	wlan_ext_p2p_kpalive_param_set_t kpalive;
} offload_cmd;

static int request(wlan_ext_cmd_t cmd, uint32_t param) {
	if (xr806_wlan_unusable())
		return -1;
	return wlan_ext_request(wlan_netif_get(WLAN_MODE_STA), cmd, param);
}

bool xr806_keepalive_start(
	const struct xr806_offload_tcp *tcp,
	const uint8_t *frames,
	uint16_t frame_len,
	uint8_t frame_count,
	uint8_t period_s,
	uint8_t wake_frames,
	bool host_sleep,
	uint32_t backup_timer_ms
) {
	size_t bytes = (size_t)frame_count * frame_len;
	// Checked before any command goes to the firmware: the SDK would turn a longer time into a short one
	if (frame_count == 0 || frame_len == 0 || period_s == 0 || bytes > XR806_KEEPALIVE_FRAME_BYTES ||
		backup_timer_ms < WAKEUP_TIMER_MIN_TIME || backup_timer_ms > XR806_WAKE_TIMER_MAX_MS)
		return false;
	wlan_ext_p2p_svr_set_t *svr = &offload_cmd.svr;
	memset(svr, 0, sizeof(*svr));
	memcpy(svr->SrcIPv4Addr, tcp->local_ip, sizeof(svr->SrcIPv4Addr));
	wlan_ext_p2p_svr_t *server = &svr->P2PServerCfgs[SERVER];
	server->Enable			   = 1;
	server->IPIdInit		   = IP_ID_INIT;
	server->TcpSeqInit		   = tcp->snd_nxt;
	server->TcpAckInit		   = tcp->rcv_nxt;
	memcpy(server->DstIPv4Addr, tcp->remote_ip, sizeof(server->DstIPv4Addr));
	server->SrcPort = tcp->local_port;
	server->DstPort = tcp->remote_port;
	memcpy(server->DstMacAddr, tcp->next_hop_mac, sizeof(server->DstMacAddr));
	server->TcpOrUdp = PROTOCOL_TCP;
	if (request(WLAN_EXT_CMD_SET_P2P_SVR, (uint32_t)svr) != 0)
		return false;

	// The frames go into the module's data before the keepalive is switched on. The window takes 32-bit accesses.
	size_t frame_words		  = (bytes + 3) / 4;
	volatile uint32_t *window = (volatile uint32_t *)FRAMES_APP_ADDRESS;
	uint32_t last			  = 0;
	for (size_t w = 0; w < frame_words; ++w) {
		last = 0;
		memcpy(&last, frames + w * 4, MIN(4, bytes - w * 4));
		window[w] = last;
	}
	// Read the last word back through the firmware, which also confirms the window mapping
	uint32_t check = 0;
	if (xr806_wlan_read_words(FRAMES_ADDRESS + (frame_words - 1) * 4, &check, 1) != 0 || check != last) {
		LT_W("WLAN keepalive: the frames read back %08lX", (unsigned long)check);
		return false;
	}

	wlan_ext_p2p_kpalive_param_set_t *kpalive = &offload_cmd.kpalive;
	memset(kpalive, 0, sizeof(*kpalive));
	kpalive->KeepAlivePeriod_s = period_s;
	kpalive->TxTimeOut_s	   = TX_TIMEOUT_S;
	kpalive->TxRetryLimit	   = TX_RETRIES;
	// The module counts this byte down for every frame it builds and sends nothing more after it reached zero
	kpalive->reserved1					   = wake_frames;
	wlan_ext_p2p_kpalive_param_cfg_t *slot = &kpalive->P2PKeepAliveParamCfgs[SERVER];
	slot->Enable						   = 1;
	slot->PayloadLen					   = frame_len;
	slot->Payload[0]					   = frame_count;
	if (request(WLAN_EXT_CMD_SET_P2P_KPALIVE_CFG, (uint32_t)kpalive) != 0)
		return false;
	if (host_sleep && request(WLAN_EXT_CMD_SET_P2P_HOST_SLEEP, 1) != 0)
		return false;
	// Backup timer, for a peer that does not send
	if (HAL_Wakeup_SetTimer_mS(backup_timer_ms) != 0) {
		xr806_keepalive_stop();
		return false;
	}
	return true;
}

bool xr806_keepalive_read_state(xr806_keepalive_state_t *state) {
	uint32_t words[STATE_WORDS];
	// A request while the driver recovers faults the CPU, as in xr806_keepalive_wake_planned()
	if (xr806_wlan_unusable() || xr806_wlan_read_words(STATE_ADDRESS, words, STATE_WORDS) != 0)
		return false;
	state->seq		 = words[0];
	state->ack		 = words[1];
	state->ip_id	 = words[2];
	state->retries	 = words[3] & 0xFF;
	state->in_flight = ((words[3] >> 8) & 0xFF) != 0;
	return true;
}

bool xr806_keepalive_wake_planned(void) {
	// The module counted the stop count (top byte of this word) down to zero: it sent its last frame
	uint32_t word = 0;
	if (xr806_wlan_unusable() || xr806_wlan_read_words(KEEPALIVE_ADDRESS, &word, 1) != 0)
		return false;
	return (word >> 24) == 0;
}

void xr806_keepalive_host_awake(void) {
	request(WLAN_EXT_CMD_SET_P2P_HOST_SLEEP, 0);
}

bool xr806_keepalive_stop(void) {
	// The host-sleep filter has a command of its own; the other two leave it on
	request(WLAN_EXT_CMD_SET_P2P_HOST_SLEEP, 0);
	// Each of the two stops the firmware's timers, so one that arrives is enough
	bool stopped = false;
	memset(&offload_cmd.kpalive, 0, sizeof(offload_cmd.kpalive));
	if (request(WLAN_EXT_CMD_SET_P2P_KPALIVE_CFG, (uint32_t)&offload_cmd.kpalive) == 0)
		stopped = true;
	memset(&offload_cmd.svr, 0, sizeof(offload_cmd.svr));
	if (request(WLAN_EXT_CMD_SET_P2P_SVR, (uint32_t)&offload_cmd.svr) == 0)
		stopped = true;
	wlan_ext_p2p_state_set(WLAN_EXT_P2P_STATE_INIT);
	return stopped;
}

// The ROM's timer list (head: first node, ..., +0x14 processing flag), the period and retransmit timers of server 0
// ({next, prev, expiry, callback, argument}) and the WLAN core's microsecond clock (counter plus an offset in RAM)
#define TIMER_LIST_HEAD	  0xFFF01C6C
#define PERIOD_TIMER	  (KEEPALIVE_ADDRESS + 0x14)
#define RETRANSMIT_TIMER  (KEEPALIVE_ADDRESS + 0x28)
#define WLAN_CLOCK		  0x0AC00004
#define WLAN_CLOCK_OFFSET 0xFFF0560C
#define TIMER_WALK_MAX	  12

void xr806_keepalive_log_timers(void) {
	uint32_t head[6]	   = {0};
	uint32_t clock		   = 0;
	uint32_t clock_offset  = 0;
	uint32_t period[5]	   = {0};
	uint32_t retransmit[5] = {0};
	xr806_wlan_read_words(TIMER_LIST_HEAD, head, 6);
	xr806_wlan_read_words(WLAN_CLOCK, &clock, 1);
	xr806_wlan_read_words(WLAN_CLOCK_OFFSET, &clock_offset, 1);
	xr806_wlan_read_words(PERIOD_TIMER, period, 5);
	xr806_wlan_read_words(RETRANSMIT_TIMER, retransmit, 5);
	LT_W(
		"WLAN timers: now %08lX (counter %08lX + %08lX), list head %08lX busy %lu flags %08lX",
		(unsigned long)(clock + clock_offset),
		(unsigned long)clock,
		(unsigned long)clock_offset,
		(unsigned long)head[0],
		(unsigned long)head[5],
		(unsigned long)head[1]
	);
	LT_W(
		"  period     %08lX %08lX %08lX %08lX %08lX",
		(unsigned long)period[0],
		(unsigned long)period[1],
		(unsigned long)period[2],
		(unsigned long)period[3],
		(unsigned long)period[4]
	);
	LT_W(
		"  retransmit %08lX %08lX %08lX %08lX %08lX",
		(unsigned long)retransmit[0],
		(unsigned long)retransmit[1],
		(unsigned long)retransmit[2],
		(unsigned long)retransmit[3],
		(unsigned long)retransmit[4]
	);
	uint32_t node = head[0];
	for (uint32_t i = 0; i < TIMER_WALK_MAX && node != 0; ++i) {
		uint32_t t[5] = {0};
		if (xr806_wlan_read_words(node, t, 5) != 0)
			break;
		LT_W(
			"  node %08lX: next %08lX prev %08lX expiry %08lX cb %08lX arg %08lX",
			(unsigned long)node,
			(unsigned long)t[0],
			(unsigned long)t[1],
			(unsigned long)t[2],
			(unsigned long)t[3],
			(unsigned long)t[4]
		);
		node = t[0];
	}
}

#endif // LT_XR806_WLAN_KEEPALIVE
