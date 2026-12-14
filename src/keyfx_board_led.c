/*
 * keyfx: the board's own LED (the blue one of the nice!nano) is on for a short time after power-up and
 * then off, instead of staying on all the time. Values: config/keyfx_led_config.h.
 */
#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

#if defined(__has_include)
#if __has_include("keyfx_led_config.h")
#include "keyfx_led_config.h"
#endif
#endif
#ifndef KEYFX_BOARD_LED_ON_MS
#define KEYFX_BOARD_LED_ON_MS 2000
#endif
#ifndef KEYFX_BOARD_LED_NODE
#define KEYFX_BOARD_LED_NODE DT_ALIAS(led0)
#endif

LOG_MODULE_REGISTER(keyfx_board_led, LOG_LEVEL_INF);

#if DT_NODE_HAS_STATUS(KEYFX_BOARD_LED_NODE, okay)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(KEYFX_BOARD_LED_NODE, gpios);
static struct k_work_delayable off_work;

static void led_off(struct k_work *work)
{
	gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
}

static int keyfx_board_led_init(void)
{
	if (!gpio_is_ready_dt(&led)) {
		LOG_WRN("board LED not ready");
		return 0;
	}
	k_work_init_delayable(&off_work, led_off);
	gpio_pin_configure_dt(&led, KEYFX_BOARD_LED_ON_MS > 0 ? GPIO_OUTPUT_ACTIVE : GPIO_OUTPUT_INACTIVE);
	if (KEYFX_BOARD_LED_ON_MS > 0) {
		k_work_schedule(&off_work, K_MSEC(KEYFX_BOARD_LED_ON_MS));
	}
	return 0;
}

SYS_INIT(keyfx_board_led_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);

#endif /* the LED node exists */
