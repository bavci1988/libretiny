/* Copyright (c) bavci1988 2026-12-02. */

#include <libretiny.h>
#include <sdk_private.h>

#include <xr806_pm.h>

#include "lwip/netif.h"
#include "net/wlan/wlan.h"
#include "net/wlan/wlan_ext_req.h"
#include "pm/pm.h"
#include "sys/xr_debug.h"

uint32_t lt_light_sleep_caps() {
	return LT_SLEEP_CAP_ENTER | LT_SLEEP_CAP_KEEPS_WIFI;
}

lt_sleep_status_t lt_light_sleep_enter(const lt_sleep_config_t *config, uint32_t *wake_reason) {
	if (config->pin >= 0 && !lt_light_sleep_pin_valid(config->pin))
		return LT_SLEEP_PIN_INVALID;
	xr806_standby_config_t standby = {
		.timer_ms	  = config->timer_ms,
		.wake_pin	  = (int8_t)config->pin,
		.wake_falling = !config->pin_high,
		.commit		  = config->commit,
		.arg		  = config->arg,
	};
	static bool pm_quiet = false;
	if (!pm_quiet) {
		// The SDK's power management prints several lines on every standby; keep only its warnings and errors
		pm_set_debug_mask(ROM_WRN_MASK | ROM_ERR_MASK | ROM_ABORT_MASK);
		pm_quiet = true;
	}
	xr806_standby_result_t result = xr806_standby_enter(&standby);
	switch (result.status) {
		case XR806_STANDBY_ENTERED:
			break;
		case XR806_STANDBY_PIN_INVALID:
			return LT_SLEEP_PIN_INVALID;
		case XR806_STANDBY_PIN_OWNED:
		case XR806_STANDBY_PIN_ACTIVE:
			return LT_SLEEP_PIN_BUSY;
		case XR806_STANDBY_REFUSED:
			return LT_SLEEP_REFUSED;
		default:
			return LT_SLEEP_FAILED;
	}
	// PM refused (e.g. the WLAN driver was still delivering data), so the chip did not sleep
	if (result.pm_return != 0) {
		if (wake_reason != NULL)
			*wake_reason = (result.event & XR806_WAKE_EVENT_WLAN) ? LT_WAKE_WIFI : 0;
		return LT_SLEEP_REFUSED;
	}
	if (wake_reason != NULL) {
		uint32_t reason = 0;
		if (result.event & XR806_WAKE_EVENT_TIMER)
			reason |= LT_WAKE_TIMER;
		if (config->pin >= 0 && (result.event & xr806_wake_pin_event(config->pin)))
			reason |= LT_WAKE_PIN;
		if (result.event & XR806_WAKE_EVENT_WLAN)
			reason |= LT_WAKE_WIFI;
		if (reason == 0 || (result.event & (XR806_WAKE_EVENT_SOFTWARE | XR806_WAKE_EVENT_INTERNAL)))
			reason |= LT_WAKE_OTHER;
		*wake_reason = reason;
	}
	return LT_SLEEP_OK;
}

bool lt_light_sleep_pin_valid(int pin) {
	return xr806_wake_pin_event(pin) != 0;
}

bool lt_wifi_set_sleep_interval(uint8_t interval, uint8_t listen_interval) {
	xr806_wlan_set_power_save(interval, listen_interval);
	// Stored for the next connection; a connected station takes it now
	struct netif *nif = wlan_netif_get(WLAN_MODE_STA);
	if (nif == NULL || !netif_is_link_up(nif))
		return true;
	return wlan_ext_request(nif, WLAN_EXT_CMD_SET_PM_DTIM, interval) == 0 &&
		   wlan_ext_request(nif, WLAN_EXT_CMD_SET_LISTEN_INTERVAL, listen_interval) == 0;
}

bool lt_uart_wait_tx_done(uint8_t port, uint32_t timeout_ms) {
	return xr806_uart_wait_tx_done(port, timeout_ms);
}

bool lt_uart_is_idle(uint8_t port) {
	return xr806_uart_hw_idle(port);
}

uint32_t lt_uart_activity(uint8_t port) {
	return xr806_uart_activity(port);
}

lt_sleep_lock_t lt_sleep_lock_create(const char *name) {
	return xr806_wakelock_create(name);
}

bool lt_sleep_lock_acquire(lt_sleep_lock_t lock) {
	return lock == NULL || xr806_wakelock_acquire(lock);
}

bool lt_sleep_lock_release(lt_sleep_lock_t lock) {
	return lock == NULL || xr806_wakelock_release(lock);
}
