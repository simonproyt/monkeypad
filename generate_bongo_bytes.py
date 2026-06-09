import os
import re
from PIL import Image

os.makedirs('screenshots', exist_ok=True)

# Parse lily_keymap.c for the arrays
with open('lily_keymap.c', 'r') as f:
    content = f.read()

# Extract idle[0]
idle_match = re.search(r'idle\[IDLE_FRAMES\]\[ANIM_SIZE\] = \{\s*\{\s*([0-9, \n]+)\}', content)
idle_str = idle_match.group(1).replace('\n', '').replace(' ', '')
idle_bytes = [int(x) for x in idle_str.split(',') if x]

# Extract tap[0]
tap_match = re.search(r'tap\[TAP_FRAMES\]\[ANIM_SIZE\] = \{\s*\{\s*([0-9, \n]+)\}', content)
tap_str = tap_match.group(1).replace('\n', '').replace(' ', '')
tap_bytes = [int(x) for x in tap_str.split(',') if x]

def generate_image(bytes_arr, filename):
    img = Image.new("1", (128, 32), 0)
    pixels = img.load()
    
    for i, byte in enumerate(bytes_arr):
        page = i // 128
        col = i % 128
        for bit in range(8):
            y = page * 8 + bit
            if (byte >> bit) & 1:
                pixels[col, y] = 1
                
    img = img.resize((512, 128), Image.Resampling.NEAREST)
    img.save(f'screenshots/{filename}')

generate_image(idle_bytes, 'oled_bongo_idle.png')
generate_image(tap_bytes, 'oled_bongo_type.png')
print("Generated true pixel art screenshots.")

# Output C Arrays
with open("Firmware/qmk/monkeypad/keymaps/default/bongo_arrays.h", "w") as f:
    f.write("static const char PROGMEM bongo_idle[512] = {\n    ")
    f.write(", ".join([str(b) for b in idle_bytes]))
    f.write("\n};\n\n")
    
    f.write("static const char PROGMEM bongo_type[512] = {\n    ")
    f.write(", ".join([str(b) for b in tap_bytes]))
    f.write("\n};\n")
print("Generated QMK Arrays in bongo_arrays.h")
