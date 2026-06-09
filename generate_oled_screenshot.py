from PIL import Image, ImageDraw, ImageFont
import os

os.makedirs('screenshots', exist_ok=True)
font = ImageFont.load_default()

def create_oled_image(filename, lines):
    img = Image.new('RGB', (128, 32), color='black')
    d = ImageDraw.Draw(img)
    
    # Draw up to 4 lines (y = 0, 8, 16, 24)
    for i, line in enumerate(lines):
        y = i * 8
        d.text((2, y), line, fill=(255, 255, 255), font=font)
        
    scaled_img = img.resize((512, 128), Image.Resampling.NEAREST)
    scaled_img.save(f'screenshots/{filename}')
    print(f"Generated screenshots/{filename}")

try:
    # 1. Main Stats Screen
    create_oled_image('oled_stats.png', [
        "Monkeypad - Live Stats",
        "",
        "CPU: 12%  RAM: 45%",
        "Rick Astley - Never Gon"
    ])

    # 2. MonkeyOS Menu
    create_oled_image('oled_menu.png', [
        "--- MonkeyOS Menu ---",
        "  View: PC Stats",
        "> View: Bongo Cat",
        "  Timeout: 60s (ON)"
    ])

    # 3. Bongo Cat App
    create_oled_image('oled_bongo.png', [
        "   /\_/\ ",
        "  ( o.o )  Typing...",
        "   > ^ <   \_"
    ])

except Exception as e:
    print(f"Error generating images: {e}")
