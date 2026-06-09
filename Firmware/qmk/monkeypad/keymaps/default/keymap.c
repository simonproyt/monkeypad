#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_A, KC_B, KC_C,
        KC_D, KC_E, KC_F,
        KC_G, KC_H, KC_I
    )
};

#if defined(ENCODER_ENABLE)
bool encoder_update_user(uint8_t index, bool clockwise) {
    if (index == 0) {
        if (clockwise) {
            tap_code(KC_VOLU);
        } else {
            tap_code(KC_VOLD);
        }
    }
    return true;
}
#endif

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

#if defined(OLED_ENABLE)
bool oled_task_user(void) {
    oled_write_ln_P(PSTR("Monkeypad"), false);
    
    // Draw CPU and RAM usage
    char stats_str[22];
    snprintf(stats_str, sizeof(stats_str), "CPU: %2d%%  RAM: %2d%%", pc_cpu, pc_ram);
    oled_write_ln(stats_str, false);
    
    // Draw currently playing song
    oled_write_ln(pc_song, false);
    return false;
}
#endif
