#include QMK_KEYBOARD_H
#include <stdio.h>

// Custom keycodes
enum custom_keycodes {
    MACRO_1 = SAFE_RANGE,
    ENC_BTN,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_A, KC_B, KC_C,
        KC_D, KC_E, KC_F,
        ENC_BTN, KC_H, KC_I
    )
};

// MonkeyOS State Machine
enum os_state {
    STATE_NORMAL,
    STATE_MENU
};
uint8_t current_state = STATE_NORMAL;
uint8_t current_view = 0; // 0: PC Stats, 1: Bongo Cat
uint8_t menu_selection = 0; // 0..2
#define MENU_ITEMS 3
uint16_t display_timeout = 0; // 0 = Always on, 60000 = 60s timeout.

// PC Stats Data
#if defined(RAW_ENABLE)
uint8_t pc_cpu = 0;
uint8_t pc_ram = 0;
char pc_song[22] = "Waiting for host...";

void raw_hid_receive(uint8_t *data, uint8_t length) {
    // We expect the first byte to be 0x01 for PC stats
    if (data[0] == 0x01) {
        pc_cpu = data[1];
        pc_ram = data[2];
        
        // Copy up to 21 bytes of the song string
        for(uint8_t i = 0; i < 21; i++) {
            pc_song[i] = data[i+3];
            if (data[i+3] == '\0') break;
        }
        pc_song[21] = '\0';
    }
}
#endif

// Intercept Keypresses for Menu System
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Wake up OLED on any keypress
    #if defined(OLED_ENABLE)
    oled_on();
    #endif

    switch (keycode) {
        case ENC_BTN:
            if (record->event.pressed) {
                if (current_state == STATE_NORMAL) {
                    current_state = STATE_MENU;
                } else if (current_state == STATE_MENU) {
                    // Apply selection
                    if (menu_selection == 0) {
                        current_view = 0;
                    } else if (menu_selection == 1) {
                        current_view = 1;
                    } else if (menu_selection == 2) {
                        if (display_timeout == 0) {
                            display_timeout = 60000;
                            #if defined(OLED_ENABLE)
                            oled_set_timeout(display_timeout);
                            #endif
                        } else {
                            display_timeout = 0;
                            #if defined(OLED_ENABLE)
                            oled_set_timeout(display_timeout);
                            #endif
                        }
                    }
                    current_state = STATE_NORMAL; // Exit menu
                }
            }
            return false; // Intercept so it doesn't try to type
    }
    return true;
}

// Encoder Action Override
#if defined(ENCODER_ENABLE)
bool encoder_update_user(uint8_t index, bool clockwise) {
    #if defined(OLED_ENABLE)
    oled_on();
    #endif

    if (current_state == STATE_MENU) {
        // Navigate Menu
        if (clockwise) {
            if (menu_selection < MENU_ITEMS - 1) menu_selection++;
        } else {
            if (menu_selection > 0) menu_selection--;
        }
    } else {
        // Normal Mode: Volume control
        if (clockwise) {
            tap_code(KC_VOLU);
        } else {
            tap_code(KC_VOLD);
        }
    }
    return true;
}
#endif

// OLED Rendering Loop
#if defined(OLED_ENABLE)
bool oled_task_user(void) {
    if (current_state == STATE_MENU) {
        // Draw MonkeyOS Menu
        oled_write_ln_P(PSTR("--- MonkeyOS Menu ---"), false);
        
        oled_write_P(menu_selection == 0 ? PSTR("> ") : PSTR("  "), false);
        oled_write_ln_P(PSTR("View: PC Stats"), false);
        
        oled_write_P(menu_selection == 1 ? PSTR("> ") : PSTR("  "), false);
        oled_write_ln_P(PSTR("View: Bongo Cat"), false);
        
        oled_write_P(menu_selection == 2 ? PSTR("> ") : PSTR("  "), false);
        if (display_timeout > 0) {
            oled_write_ln_P(PSTR("Timeout: 60s (ON)"), false);
        } else {
            oled_write_ln_P(PSTR("Timeout: OFF"), false);
        }
        return false;
    }

    if (current_view == 0) {
        // View 0: PC Stats & Song
        oled_write_ln_P(PSTR("Monkeypad - Live Stats"), false);
        
        char stats_str[22];
        snprintf(stats_str, sizeof(stats_str), "CPU: %2d%%  RAM: %2d%%", pc_cpu, pc_ram);
        oled_write_ln(stats_str, false);
        
        oled_write_ln(pc_song, false);
        
    } else if (current_view == 1) {
        // View 1: Animated Bongo Cat
        oled_write_ln_P(PSTR("   /\\_/\\ "), false);
        if (timer_read() % 1000 > 500) {
            oled_write_ln_P(PSTR("  ( o.o )  Typing..."), false);
            oled_write_ln_P(PSTR("   > ^ <   \\_\\_"), false);
        } else {
            oled_write_ln_P(PSTR("  ( -.- )  Typing..."), false);
            oled_write_ln_P(PSTR("   > ^ <   _/_/"), false);
        }
    }
    return false;
}
#endif
