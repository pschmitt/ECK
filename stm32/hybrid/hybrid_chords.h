#ifndef HYBRID_CHORDS_H
#define HYBRID_CHORDS_H

#include <stdbool.h>
#include <stdint.h>

/* Hybrid Bluetooth chords, all Fn+Ctrl (PFU's Q, X and Z+Delete take Fn only): 1..4 select a host
 * slot, 0 USB; Q pairing standby, then 1..4 pairs, Delete+1..4 forgets a host and Delete+Z forgets
 * all; X cancels; U allows Bluetooth firmware updates for 5 minutes. */
typedef enum {
    CHORD_NONE,
    CHORD_SELECT,    /* *slot */
    CHORD_PAIR,      /* *slot */
    CHORD_DELETE,    /* *slot */
    CHORD_USB,
    CHORD_STANDBY,
    CHORD_CANCEL,
    CHORD_CLEAR_ALL,
    CHORD_ARM_UPDATE, /* U: allow firmware updates over Bluetooth for a while */
} hybrid_chord_t;

/* Chord for the key at flat index pos pressed while Fn is held (by position, not keycode). */
hybrid_chord_t hybrid_chord(int pos, bool ctrl, bool delete_held, bool standby, bool pairing, uint8_t *slot);

/* Bluetooth keycodes: the chords' actions on any key, set in VIA or Vial. Custom keycodes 2-10 of
 * via.json (after System 1 and 2), so the values must not change. BT 1..4 select a slot, or in
 * pairing standby pair it (forget it with Delete held), as Fn+Ctrl+1..4. BT Forget All acts like
 * Fn+Ctrl+Delete+Z (pairing standby, Delete held), BT Allow Update like Fn+Ctrl+U. As keycodes a
 * connected host could put these two on any key (fork choice, not upstream). */
enum {
    HHKB_BT_1 = 0x7E02,
    HHKB_BT_2,
    HHKB_BT_3,
    HHKB_BT_4,
    HHKB_BT_USB,
    HHKB_BT_PAIR,
    HHKB_BT_CANCEL,
    HHKB_BT_FORGET_ALL,
    HHKB_BT_UPDATE,
    HHKB_BT_LAST = HHKB_BT_UPDATE,
};

/* Chord action for a Bluetooth keycode; CHORD_NONE for any other key. */
hybrid_chord_t hybrid_bt_key(uint32_t key, bool delete_held, bool standby, bool pairing, uint8_t *slot);

#endif
