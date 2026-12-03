#pragma once
#include <stdint.h>

/* op codes, carried in the top byte of the behavior's first parameter */
#define KEYFX_OP_CMD   0x00 /* user command from a key (&kfx KFX_xxx n) */
#define KEYFX_OP_STATE 0x01 /* central -> peripheral: layers, mods, flags */
#define KEYFX_OP_FX    0x02 /* central -> peripheral: start an effect     */
#define KEYFX_OP_LEADER_A 0x03 /* central -> peripheral: leader lights, positions 0-13  */
#define KEYFX_OP_LEADER_B 0x04 /* central -> peripheral: leader lights, positions 14-27 */
#define KEYFX_OP_LEADER_C 0x05 /* central -> peripheral: leader lights, positions 28-41 */
#define KEYFX_OP_VOL   0x06 /* central -> peripheral: volume setup lights (stage, level) */
#define KEYFX_OP_MACRO 0x07 /* central -> peripheral: macro recorder lights (mode, slot, full slots) */
#define KEYFX_OP_BEAT  0x08 /* central -> peripheral: macro beat lights (waiting, automatic, beat key) */

/* Called by the behavior driver on whichever half receives the invocation. */
void keyfx_engine_command(uint32_t param1, uint32_t param2);

/* Central only: run the behavior on the peripheral (and locally, where it is ignored). */
void keyfx_sync_send(uint32_t param1, uint32_t param2);

/* Start the effect named in CI_EFFECT (central only; ignored elsewhere). `origin_pos` is
 * the key position the effect starts from (0-41). */
void keyfx_play_by_name(const char *name, uint8_t origin_pos);

struct zmk_behavior_binding;
struct zmk_behavior_binding_event;

/* Central only: called for every behavior ZMK runs (through the link-time hook). */
void keyfx_on_binding(const struct zmk_behavior_binding *binding,
                     const struct zmk_behavior_binding_event *event);

/* Central only: starts the bootloader light effect when `binding` is &bootloader and returns
 * how long (ms) the reboot should wait; 0 = not the bootloader, run it at once. */
uint32_t keyfx_boot_check(const struct zmk_behavior_binding *binding,
                          const struct zmk_behavior_binding_event *event);
