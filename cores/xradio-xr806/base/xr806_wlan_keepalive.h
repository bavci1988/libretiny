/* Copyright (c) bavci1988 2026-12-02. */

#pragma once

// Keepalive in the WLAN firmware: while the CPU sleeps, the WLAN core sends prepared frames on one TCP connection,
// so the peer does not time it out and wake the CPU. Available with board_build.xr806_wlan_keepalive = yes
// (LT_XR806_WLAN_KEEPALIVE), which builds the changed WLAN firmware (tools/xr806_wlan_fw) and links it into the
// application. The flash image keeps the stock firmware; xr806_wlan_fw_serve_patched() picks what the WLAN driver
// loads the next time it starts the core.
//
// Flow on the application side:
// 1. before the sleep, xr806_tcp_capture_begin() on the task that owns the socket, write the frames (they stay in the
//    capture), xr806_tcp_capture_end();
// 2. xr806_offload_read_tcp() for the connection, then xr806_keepalive_start() with the captured frames;
// 3. after the wake, xr806_keepalive_read_state() and xr806_keepalive_stop(): the frames the firmware sent move
//    lwIP's sequence numbers (xr806_offload_advance()), the others are sent with xr806_tcp_write().

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Room for the frames in the keepalive module of the WLAN firmware, and so in the capture
#define XR806_KEEPALIVE_FRAME_BYTES 704

// WLAN core and driver

/** The driver gave up on the WLAN core (its requests may then fault the CPU), or the station link is down. */
bool xr806_wlan_unusable(void);
/** The driver gave up on the WLAN core ("fatal error occured"); leave the driver alone. */
bool xr806_wlan_driver_failed(void);
/** The driver's stay-awake timer runs (after a DTIM beacon with buffered broadcasts); it refuses a suspend then. */
bool xr806_wlan_driver_stay_awake(void);
/** Reads up to 16 words of WLAN core memory (WLAN core addresses). 0 on success, else the driver's error. */
int xr806_wlan_read_words(uint32_t address, uint32_t *words, uint32_t count);
/**
 * Brings the WLAN core's power domain back after it hung in standby: the wake request first, then a reset.
 * @return 0 if it was alive, 1 after a wake, 2 after a reset, 3 when it stays down
 */
uint8_t xr806_wlan_revive_domain(void);

// Firmware

/** Which firmware the WLAN driver gets the next time it starts the core: the changed one, or the stock one. */
void xr806_wlan_fw_serve_patched(bool patched);
/** Size of the changed firmware in the application. */
uint32_t xr806_wlan_fw_patched_size(void);
/** Bytes of the changed firmware served since the last xr806_wlan_restart() (or boot). */
uint32_t xr806_wlan_fw_served_bytes(void);
/** Stops and starts the WLAN core, which loads the firmware chosen by xr806_wlan_fw_serve_patched(). */
void xr806_wlan_restart(void);
/** Reads back from the running WLAN core whether it runs the changed firmware; logs what it found if not. */
bool xr806_wlan_fw_patched_running(void);

// Frames written by the application

/** Writes of the calling task stay in the capture instead of going out, until xr806_tcp_capture_end(). */
void xr806_tcp_capture_begin(void);
/**
 * Ends the capture.
 * @param fd socket of the first write, or -1
 * @param len bytes captured
 * @return the captured bytes (valid until the next capture); NULL if a write did not fit or went to another socket
 */
const uint8_t *xr806_tcp_capture_end(int *fd, uint16_t *len);
/** Bytes captured so far; also while the capture is open. */
uint16_t xr806_tcp_capture_len(void);
/** A write did not fit or went to another socket; also while the capture is open. */
bool xr806_tcp_capture_overflow(void);
/** The captured bytes of the last capture, also after an overflow. */
const uint8_t *xr806_tcp_captured(void);
/** Writes to the socket directly (never captured). */
ssize_t xr806_tcp_write(int fd, const void *data, size_t size);
/** Uptime in ms of the last write that went out, on any socket. */
uint32_t xr806_tcp_last_write_ms(void);

// The TCP connection

struct xr806_offload_tcp {
	uint32_t snd_nxt; //!< next sequence number this side sends
	uint32_t rcv_nxt; //!< next sequence number expected from the peer
	uint8_t local_ip[4];
	uint8_t remote_ip[4];
	uint8_t next_hop_mac[6]; //!< the peer itself on the local subnet, else the gateway
	uint16_t local_port;
	uint16_t remote_port;
	uint8_t established; //!< ESTABLISHED, with no unsent or unacknowledged data
};

/**
 * Reads the lwIP state of a TCP socket on the station interface.
 * @return 0 on success; -1 no such TCP socket; -2 not IPv4 or no IPv4 address; -3 next hop MAC not in the ARP table
 */
int xr806_offload_read_tcp(int fd, struct xr806_offload_tcp *out);
/**
 * Counts bytes the WLAN firmware sent on the connection and the peer acknowledged as sent and acknowledged by lwIP.
 * @return 0 on success; -1 without an established connection; -2 with data of lwIP's own still unsent or unacked
 */
int xr806_offload_advance(int fd, uint32_t bytes);

// Keepalive in the WLAN firmware

typedef struct {
	uint32_t seq;	//!< the firmware's sequence number: lwIP's plus the bytes of every acknowledged frame
	uint32_t ack;	//!< the firmware's acknowledgement number
	uint32_t ip_id; //!< IP ID; also counts other frames, so only for diagnostics
	uint8_t retries;
	bool in_flight; //!< a frame waits for its acknowledgement
} xr806_keepalive_state_t;

/**
 * Starts the keepalive: the firmware sends frame k after the peer acknowledged k frames, one per period, and stops
 * after wake_frames frames, so that the peer's own message wakes the CPU. Also sets the CPU's wake timer to
 * backup_timer_ms (WAKEUP_TIMER_MIN_TIME to XR806_WAKE_TIMER_MAX_MS), for a peer that does not send. A standby
 * entered after this may replace that timer with its own.
 * @param frames frame_count frames of frame_len bytes, back to back (at most XR806_KEEPALIVE_FRAME_BYTES)
 * @param host_sleep tell the firmware that the host sleeps (it then filters what wakes it)
 * @return false if the firmware refused; call xr806_keepalive_stop() then
 */
bool xr806_keepalive_start(
	const struct xr806_offload_tcp *tcp,
	const uint8_t *frames,
	uint16_t frame_len,
	uint8_t frame_count,
	uint8_t period_s,
	uint8_t wake_frames,
	bool host_sleep,
	uint32_t backup_timer_ms
);
/** Reads the firmware's state; false if the WLAN core did not answer. */
bool xr806_keepalive_read_state(xr806_keepalive_state_t *state);
/** The firmware sent its last frame, so what woke the CPU is the peer's own message (the planned wake). */
bool xr806_keepalive_wake_planned(void);
/** Ends host sleep in the firmware; before reading the final state. */
void xr806_keepalive_host_awake(void);
/**
 * Stops the keepalive and clears the connection from the firmware.
 * @return false if no stop command reached the firmware, which may then still send on the connection. True means it
 *         stopped sending; the connection is only cleared when the server command arrived too.
 */
bool xr806_keepalive_stop(void);
/** Logs the WLAN core's timers, for keepalive timers that stopped firing. */
void xr806_keepalive_log_timers(void);

#ifdef __cplusplus
} // extern "C"
#endif
