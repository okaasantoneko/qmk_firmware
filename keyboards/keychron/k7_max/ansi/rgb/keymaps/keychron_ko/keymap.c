/* Copyright 2024 ~ 2026 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H
#include "keychron_common.h"
#include "keymap_japanese.h"
#include "eeconfig.h"

enum layers {
    MAC_BASE,
    WIN_BASE,
    MAC_FN1,
    WIN_FN1,
    FN2,
};

// KC_KO_ON / KC_KO_OFF: VIA カスタムキーとして割り当て可能にするため NEW_SAFE_RANGE (= QK_KB_16 = 0x7E10) を使用
// VIA JSON の customKeycodes インデックス 16, 17 に対応する
enum custom_keycodes {
    KC_KO_ON = NEW_SAFE_RANGE,
    KC_KO_OFF,
};

typedef union {
    uint32_t raw;
    struct {
        bool ko_enabled : 1;
    };
} user_config_t;

static user_config_t user_config;

void eeconfig_init_user(void) {
    user_config.raw        = 0;
    user_config.ko_enabled = false;
    eeconfig_update_user(user_config.raw);
}

void keyboard_post_init_user(void) {
    user_config.raw = eeconfig_read_user();
    if (user_config.ko_enabled) {
        key_override_on();
    } else {
        key_override_off();
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case KC_KO_ON:
            if (record->event.pressed) {
                key_override_on();
                user_config.ko_enabled = true;
                eeconfig_update_user(user_config.raw);
            }
            return false;
        case KC_KO_OFF:
            if (record->event.pressed) {
                key_override_off();
                user_config.ko_enabled = false;
                eeconfig_update_user(user_config.raw);
            }
            return false;
    }
    return true;
}

#define FN1_MAC MO(MAC_FN1)
#define FN1_WIN MO(WIN_FN1)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [MAC_BASE] = LAYOUT_ansi_68(
        KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,            KC_DEL,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,            KC_HOME,
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,             KC_PGUP,
        KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,                      KC_RSFT,  KC_UP,    KC_PGDN,
        KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                                 KC_RCMMD, FN1_MAC,  MO(FN2),  KC_LEFT,  KC_DOWN,  KC_RGHT),

    [WIN_BASE] = LAYOUT_ansi_68(
        KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,            KC_DEL,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,            KC_HOME,
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,             KC_PGUP,
        KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,                      KC_RSFT,  KC_UP,    KC_PGDN,
        KC_LCTL,  KC_LGUI,  KC_LALT,                                KC_SPC,                                 KC_RALT,  FN1_WIN,  MO(FN2),  KC_LEFT,  KC_DOWN,  KC_RGHT),

    [MAC_FN1] = LAYOUT_ansi_68(
        KC_GRV,   KC_BRID,  KC_BRIU,  KC_MCTRL, KC_LNPAD, UG_VALD,  UG_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,            _______,
        _______,  BT_HST1,  BT_HST2,  BT_HST3,  P2P4G,    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            KC_END,
        UG_TOGG,  UG_NEXT,  UG_VALU,  UG_HUEU,  UG_SATU,  UG_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,            _______,            _______,
        _______,  UG_PREV,  UG_VALD,  UG_HUED,  UG_SATD,  UG_SPDD,  _______,  _______,  _______,  _______,  _______,                      _______,  _______,  _______,
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______),

    [WIN_FN1] = LAYOUT_ansi_68(
        KC_GRV,   KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  UG_VALD,  UG_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,            _______,
        _______,  BT_HST1,  BT_HST2,  BT_HST3,  P2P4G,    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            KC_END,
        UG_TOGG,  UG_NEXT,  UG_VALU,  UG_HUEU,  UG_SATU,  UG_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,            _______,            _______,
        _______,  UG_PREV,  UG_VALD,  UG_HUED,  UG_SATD,  UG_SPDD,  _______,  _______,  _______,  _______,  _______,                      _______,  _______,  _______,
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______),

    [FN2] = LAYOUT_ansi_68(
        KC_TILD,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   _______,            _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,            _______,
        _______,  _______,  _______,  _______,  _______,  BAT_LVL,  _______,  _______,  _______,  _______,  _______,                      _______,  _______,  _______,
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______),
};
// clang-format on

// Key Overrides: ANSI keyboard on JIS Windows layout
// Unshifted overrides — fire only when Shift is NOT held
static const key_override_t ko_eql  = ko_make_with_layers_negmods_and_options(0, KC_EQL,  JP_EQL,  ~0, MOD_MASK_SHIFT, ko_option_no_reregister_trigger); // = (not ^)
static const key_override_t ko_lbrc = ko_make_with_layers_negmods_and_options(0, KC_LBRC, JP_LBRC, ~0, MOD_MASK_SHIFT, ko_option_no_reregister_trigger); // [ (not @)
static const key_override_t ko_rbrc = ko_make_with_layers_negmods_and_options(0, KC_RBRC, JP_RBRC, ~0, MOD_MASK_SHIFT, ko_option_no_reregister_trigger); // ] (not [)
static const key_override_t ko_bsls = ko_make_with_layers_negmods_and_options(0, KC_BSLS, JP_BSLS, ~0, MOD_MASK_SHIFT, ko_option_no_reregister_trigger); // \ (not ])
static const key_override_t ko_quot = ko_make_with_layers_negmods_and_options(0, KC_QUOT, JP_QUOT, ~0, MOD_MASK_SHIFT, ko_option_no_reregister_trigger); // ' (not :)
static const key_override_t ko_grv  = ko_make_with_layers_negmods_and_options(0, KC_GRV,  JP_GRV,  ~0, MOD_MASK_SHIFT, ko_option_no_reregister_trigger); // ` (not 全/半)

// Shifted overrides — Shift + key → correct ANSI symbol via JIS keycode
static const key_override_t ko_s2    = ko_make_basic(MOD_MASK_SHIFT, KC_2,    JP_AT);   // Shift+2  → @
static const key_override_t ko_s6    = ko_make_basic(MOD_MASK_SHIFT, KC_6,    JP_CIRC); // Shift+6  → ^
static const key_override_t ko_s7    = ko_make_basic(MOD_MASK_SHIFT, KC_7,    JP_AMPR); // Shift+7  → &
static const key_override_t ko_s8    = ko_make_basic(MOD_MASK_SHIFT, KC_8,    JP_ASTR); // Shift+8  → *
static const key_override_t ko_s9    = ko_make_basic(MOD_MASK_SHIFT, KC_9,    JP_LPRN); // Shift+9  → (
static const key_override_t ko_s0    = ko_make_basic(MOD_MASK_SHIFT, KC_0,    JP_RPRN); // Shift+0  → )
static const key_override_t ko_smins = ko_make_basic(MOD_MASK_SHIFT, KC_MINS, JP_UNDS); // Shift+-  → _
static const key_override_t ko_seql  = ko_make_basic(MOD_MASK_SHIFT, KC_EQL,  JP_PLUS); // Shift+=  → +
static const key_override_t ko_slbrc = ko_make_basic(MOD_MASK_SHIFT, KC_LBRC, JP_LCBR); // Shift+[  → {
static const key_override_t ko_srbrc = ko_make_basic(MOD_MASK_SHIFT, KC_RBRC, JP_RCBR); // Shift+]  → }
static const key_override_t ko_sbsls = ko_make_basic(MOD_MASK_SHIFT, KC_BSLS, JP_PIPE); // Shift+\  → |
static const key_override_t ko_sscln = ko_make_basic(MOD_MASK_SHIFT, KC_SCLN, JP_COLN); // Shift+;  → :
static const key_override_t ko_squot = ko_make_basic(MOD_MASK_SHIFT, KC_QUOT, JP_DQUO); // Shift+'  → "
static const key_override_t ko_sgrv  = ko_make_basic(MOD_MASK_SHIFT, KC_GRV,  JP_TILD); // Shift+`  → ~

const key_override_t *key_overrides[] = {
    &ko_eql,  &ko_lbrc, &ko_rbrc, &ko_bsls, &ko_quot, &ko_grv,
    &ko_s2,   &ko_s6,   &ko_s7,   &ko_s8,   &ko_s9,   &ko_s0,   &ko_smins, &ko_seql,
    &ko_slbrc, &ko_srbrc, &ko_sbsls, &ko_sscln, &ko_squot, &ko_sgrv,
    NULL
};
