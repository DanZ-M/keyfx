/* ===========================================================================
 * keyfx_led_config.h - the small LED of the board itself (the blue one of the nice!nano).
 * Copy it to your ZMK config folder (config/keyfx_led_config.h). Without it these values are used.
 * Switch the whole thing off with CONFIG_KEYFX_BOARD_LED=n in the .conf file.
 *
 * After power-up the LED is on for KEYFX_BOARD_LED_ON_MS, then it is turned off and stays off.
 * =========================================================================== */

#define KEYFX_BOARD_LED_ON_MS   2000   /* 0: turn it off at once */
#define KEYFX_BOARD_LED_NODE    DT_ALIAS(led0) /* the board's LED; for another one use DT_NODELABEL(name) */
