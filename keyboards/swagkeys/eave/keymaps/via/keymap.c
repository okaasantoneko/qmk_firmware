/*
Copyright 2024 Swagkeys

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#include QMK_KEYBOARD_H
#include "keymap_japanese.h"
#include "eeconfig.h"

typedef union {
    uint32_t raw;
    struct {
        bool ko_enabled : 1;
    };
} user_config_t;

static user_config_t user_config;

// EEPROMが未初期化または EE_CLR 後に呼ばれる。デフォルト値を書き込む。
void eeconfig_init_user(void) {
    user_config.raw        = 0;
    user_config.ko_enabled = false; // デフォルト: 無効
    eeconfig_update_user(user_config.raw);
}

// 起動時に呼ばれる。EEPROMから状態を読み込み Key Override に反映する。
void keyboard_post_init_user(void) {
    user_config.raw = eeconfig_read_user();
    if (user_config.ko_enabled) {
        key_override_on();
    } else {
        key_override_off();
    }
}

// KO_ON / KO_OFF 押下時に Key Override の状態を切り替え、EEPROMに保存する。
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case QK_KB_0: // KO ON  (VIA: CUSTOM(0) = 0x7E00)
            if (record->event.pressed) {
                key_override_on();
                user_config.ko_enabled = true;
                eeconfig_update_user(user_config.raw);
            }
            return false;
        case QK_KB_1: // KO OFF (VIA: CUSTOM(1) = 0x7E01)
            if (record->event.pressed) {
                key_override_off();
                user_config.ko_enabled = false;
                eeconfig_update_user(user_config.raw);
            }
            return false;
    }
    return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_65_ansi(
        KC_GRV,  KC_1,    KC_2,    KC_3,   KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,   KC_0,    KC_MINS, KC_EQL,  KC_BSPC, KC_BSLS, KC_BSPC,  KC_DEL,
        KC_TAB,  KC_Q,    KC_W,    KC_E,   KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,   KC_P,    KC_LBRC, KC_RBRC, KC_BSLS, KC_HOME,
        KC_CAPS, KC_A,    KC_S,    KC_D,   KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,   KC_SCLN, KC_QUOT, KC_ENT,                    KC_PGUP,
        KC_LSFT,          KC_Z,    KC_X,    KC_C,   KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM,KC_DOT,  KC_SLSH,          KC_RSFT, KC_UP,   KC_PGDN,
        KC_LCTL, KC_LGUI, KC_LALT,                           KC_SPC,                            KC_RALT, MO(1),            KC_LEFT, KC_DOWN, KC_RGHT),

    [1] = LAYOUT_65_ansi(
        QK_BOOT, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  _______, _______, _______,  KC_MUTE,
        _______, UG_TOGG, UG_VALU, UG_SPDU, UG_HUEU, UG_SATU, _______, _______, _______, _______, KC_PSCR, KC_SCRL, KC_PAUS, _______, KC_END,
        _______, UG_NEXT, UG_VALD, UG_SPDD, UG_HUED, UG_SATD, _______, _______, _______, _______, _______, _______, _______,                   KC_VOLU,
        _______,          _______, _______, _______, _______, _______, NK_TOGG, _______, _______, _______, _______,          _______, KC_PGUP, KC_VOLD,
        _______, _______, _______,                            EE_CLR,                            KC_APP,  _______,          KC_HOME, KC_PGDN, KC_END),

    [2] = LAYOUT_65_ansi(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,                   _______,
        _______,          _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______, _______, _______,
        _______, _______, _______,                            _______,                            _______, _______,          _______, _______, _______),

    [3] = LAYOUT_65_ansi(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,                   _______,
        _______,          _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______, _______, _______,
        _______, _______, _______,                            _______,                            _______, _______,          _______, _______, _______),
};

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
