/* dip_modes.c built with HHKB_CHORD_ALT (ANSI, and JIS with HHKB_JIS): the Fn chords take the left
 * Alt by position, following SW5 (Alt and ◇ swapped) to the left ◇; Ctrl is no chord key any more. */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include "keys.h"

static uint16_t state = 1;
static uint8_t dips;
uint16_t layers_get_state(void) { return state; }
int16_t keyboard_get_flat_key_index(uint8_t row, uint8_t col) { return (int16_t)(row * 15 + col); }
uint8_t dip_switch_read(void) { return dips; }
static int last_blinks;
void indicators_blink(uint8_t count) { last_blinks = count; }
#ifdef VIAL_ENABLE
void via_mode_toggle(void) {}
#endif
#include "dip_modes.c"

static void boot(uint8_t sw) { dips = sw; state = 1; dip_modes_early_init(); }
static bool key(int idx, bool pressed) { return dip_modes_matrix_change((uint8_t)(idx / 15), (uint8_t)(idx % 15), pressed); }
#define SW(n) (1U << ((n) - 1))

int main(void) {
    // Fn + left Alt + W toggles the mode and is swallowed; Fn + Ctrl + W is ordinary keys.
    boot(0);
    unsigned start = s_mode;
    key(POS_FN, true);
    key(POS_CTRL, true);
    assert(!hhkb_ctrl_held());
    assert(!key(POS_W, true) && !key(POS_W, false) && s_mode == start);
    key(POS_CTRL, false);
    key(POS_LALT, true);
    assert(hhkb_ctrl_held());
    assert(key(POS_W, true) && key(POS_W, false) && s_mode != start);
    key(POS_LALT, false);
    key(POS_FN, false);
    assert(!hhkb_ctrl_held());

    // SW5: Alt and ◇ swapped, the chord follows the Alt to the left ◇ position.
    boot(SW(5));
    key(POS_LGUI, true);
    assert(hhkb_ctrl_held());
    key(POS_LGUI, false);
    key(POS_LALT, true);
    assert(!hhkb_ctrl_held());
    key(POS_LALT, false);
#ifndef HHKB_JIS
    // ANSI SW4 + SW5: the left ◇ is Fn, so the chord keeps the Alt position.
    boot(SW(4) | SW(5));
    key(POS_LALT, true);
    assert(hhkb_ctrl_held());
    key(POS_LALT, false);
#endif
    return 0;
}
