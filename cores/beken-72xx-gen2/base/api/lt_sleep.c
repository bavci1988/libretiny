#include <libretiny.h>
#include <sdk_private.h>

#include <driver/uart.h>
#include <modules/pm.h>
#include <modules/wifi.h>

#include <FreeRTOS.h>
#include <task.h>

extern bk_err_t uart_read_ready(uart_id_t id);

// UART activity: bytes sent and received, counted by SerialClass
uint32_t lt_uart_activity_count[UART_ID_MAX];

bool lt_light_sleep_allow(bool allow) {
	// ARMINO enters its low-voltage sleep from the FreeRTOS idle task only while every module votes for it;
	// the APP vote is the one held back after boot
	return bk_pm_module_vote_sleep_ctrl(PM_SLEEP_MODULE_NAME_APP, allow ? 1 : 0, 0) == BK_OK;
}

uint32_t lt_light_sleep_caps() {
	// ARMINO only sleeps from the idle task; WiFi, lwIP and timers keep running on the same CPU
	return LT_SLEEP_CAP_AUTO | LT_SLEEP_CAP_KEEPS_WIFI;
}

bool lt_wifi_set_sleep_interval(uint8_t interval, uint8_t listen_interval) {
	// ARMINO counts beacons, not DTIM periods; the listen interval sent to the access point is its own, so only 0
	// (the chip default) can be kept
	bool ok = bk_wifi_send_listen_interval_req(interval ? interval : 1) == BK_OK;
	return ok && listen_interval == 0;
}

bool lt_uart_set_rx_enabled(uint8_t port, bool enabled) {
	if (port >= UART_ID_MAX)
		return false;
	return bk_uart_set_enable_rx((uart_id_t)port, enabled) == BK_OK;
}

bool lt_uart_wait_tx_done(uint8_t port, uint32_t timeout_ms) {
	if (port >= UART_ID_MAX)
		return false;
	TickType_t start = xTaskGetTickCount();
	while (!bk_uart_is_tx_over((uart_id_t)port)) {
		if ((xTaskGetTickCount() - start) * portTICK_PERIOD_MS >= timeout_ms)
			return false;
		vTaskDelay(1);
	}
	// the FIFO is empty; wait for the last character in the shift register
	bk_uart_wait_tx_over((uart_id_t)port);
	return true;
}

bool lt_uart_is_idle(uint8_t port) {
	if (port >= UART_ID_MAX)
		return false;
	return bk_uart_is_tx_over((uart_id_t)port) && uart_read_ready((uart_id_t)port) != BK_OK;
}

uint32_t lt_uart_activity(uint8_t port) {
	if (port >= UART_ID_MAX)
		return 0;
	return __atomic_load_n(&lt_uart_activity_count[port], __ATOMIC_RELAXED);
}
