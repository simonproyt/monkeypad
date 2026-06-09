#include QMK_KEYBOARD_H
#include <stdio.h>
#include "bongo_arrays.h"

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

// MonkeyOS EEPROM Storage
typedef union {
    uint32_t raw;
    struct {
        uint8_t current_view : 8;
        uint8_t timeout_idx : 8;
    };
} user_config_t;

user_config_t user_config;
uint32_t timeout_mapping[] = {0, 15000, 60000, 300000}; // 0=OFF, 15s, 60s, 5m

void eeconfig_init_user(void) {
    user_config.raw = 0;
    user_config.current_view = 0;
    user_config.timeout_idx = 2; // Default to 60s
    eeconfig_update_user(user_config.raw);
}

uint32_t my_oled_timer = 0;

void keyboard_post_init_user(void) {
    user_config.raw = eeconfig_read_user();
    
    // Fallback if EEPROM is corrupted or uninitialized
    if (user_config.timeout_idx > 3 || user_config.current_view > 1) {
        eeconfig_init_user();
    }
    
    my_oled_timer = timer_read32();
}

// MonkeyOS State Machine
enum os_state {
    STATE_NORMAL,
    STATE_MENU
};
uint8_t current_state = STATE_NORMAL;
uint8_t menu_selection = 0; // 0..2
#define MENU_ITEMS 3

// Bongo Cat Typing Timer
uint16_t bongo_timer = 0;

// Volume Overlay Timer
uint32_t volume_overlay_timer = 0;

// PC Stats Data
#if defined(RAW_ENABLE)
uint8_t pc_cpu = 0;
uint8_t pc_ram = 0;
uint8_t pc_volume = 0;
char pc_song[22] = "Waiting for host...";

void raw_hid_receive(uint8_t *data, uint8_t length) {
    if (data[0] == 0x01) {
        pc_cpu = data[1];
        pc_ram = data[2];
        for(uint8_t i = 0; i < 21; i++) {
            pc_song[i] = data[i+3];
            if (data[i+3] == '\0') break;
        }
        pc_song[21] = '\0';
        pc_volume = data[24];
    }
}
#endif

// Intercept Keypresses for Menu System & Animations
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Record physical tap for Bongo Cat and Timeout
    if (record->event.pressed) {
        bongo_timer = timer_read();
        my_oled_timer = timer_read32();
    }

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
                        user_config.current_view = 0;
                        eeconfig_update_user(user_config.raw);
                    } else if (menu_selection == 1) {
                        user_config.current_view = 1;
                        eeconfig_update_user(user_config.raw);
                    } else if (menu_selection == 2) {
                        // Cycle timeout: 0 -> 1 -> 2 -> 3 -> 0
                        user_config.timeout_idx = (user_config.timeout_idx + 1) % 4;
                        eeconfig_update_user(user_config.raw);
                    }
                    current_state = STATE_NORMAL; // Exit menu
                }
            }
            return false; // Intercept so it doesn't type
    }
    return true;
}

// Encoder Action Override
#if defined(ENCODER_ENABLE)
bool encoder_update_user(uint8_t index, bool clockwise) {
    bongo_timer = timer_read(); // Turning knob triggers typing animation
    my_oled_timer = timer_read32();
    volume_overlay_timer = timer_read32();
    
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
    // Custom OLED Timeout Logic
    if (user_config.timeout_idx > 0) {
        if (timer_elapsed32(my_oled_timer) > timeout_mapping[user_config.timeout_idx]) {
            oled_off();
            return false;
        } else {
            oled_on();
        }
    } else {
        oled_on();
    }

    // High Priority Volume Overlay
    if (timer_elapsed32(volume_overlay_timer) < 2000) {
        oled_write_ln_P(PSTR("    --- Volume ---"), false);
        oled_write_ln_P(PSTR(""), false);
        
        // Draw progress bar
        oled_write_P(PSTR(" ["), false);
        uint8_t bars = (pc_volume + 5) / 10; // 0 to 10 bars
        for (uint8_t i = 0; i < 10; i++) {
            if (i < bars) oled_write_P(PSTR("|"), false);
            else oled_write_P(PSTR(" "), false);
        }
        oled_write_P(PSTR("] "), false);
        
        char vol_str[8];
        snprintf(vol_str, sizeof(vol_str), "%d%%", pc_volume);
        oled_write_ln(vol_str, false);
        
        return false;
    }

    if (current_state == STATE_MENU) {
        // Draw MonkeyOS Menu
        oled_write_ln_P(PSTR("--- MonkeyOS Menu ---"), false);
        
        oled_write_P(menu_selection == 0 ? PSTR("> ") : PSTR("  "), false);
        oled_write_ln_P(PSTR("View: PC Stats"), false);
        
        oled_write_P(menu_selection == 1 ? PSTR("> ") : PSTR("  "), false);
        oled_write_ln_P(PSTR("View: Bongo Cat"), false);
        
        oled_write_P(menu_selection == 2 ? PSTR("> ") : PSTR("  "), false);
        
        // Print current timeout setting
        if (user_config.timeout_idx == 0) oled_write_ln_P(PSTR("Timeout: OFF"), false);
        else if (user_config.timeout_idx == 1) oled_write_ln_P(PSTR("Timeout: 15s"), false);
        else if (user_config.timeout_idx == 2) oled_write_ln_P(PSTR("Timeout: 60s"), false);
        else if (user_config.timeout_idx == 3) oled_write_ln_P(PSTR("Timeout: 5m"), false);
        
        return false;
    }

    if (user_config.current_view == 0) {
        // View 0: PC Stats & Song
        oled_write_ln_P(PSTR("Monkeypad - Live Stats"), false);
        
        char stats_str[22];
        snprintf(stats_str, sizeof(stats_str), "CPU: %2d%%  RAM: %2d%%", pc_cpu, pc_ram);
        oled_write_ln(stats_str, false);
        
        oled_write_ln(pc_song, false);
        
    } else if (user_config.current_view == 1) {
        // View 1: Reactive Bongo Cat Pixel Art
        oled_set_cursor(0, 0);
        // If a key was pressed within the last 150ms, Bongo Cat slams his paws down!
        if (timer_elapsed(bongo_timer) < 150) {
            oled_write_raw_P(bongo_type, sizeof(bongo_type));
        } else {
            // Idle animation
            oled_write_raw_P(bongo_idle, sizeof(bongo_idle));
        }
    }
    return false;
}
#endif
