from PIL import Image, ImageDraw, ImageFont

# Create a 128x32 image (typical QMK OLED size)
img = Image.new('RGB', (128, 32), color = 'black')
d = ImageDraw.Draw(img)

# QMK default font is approximately 6x8 pixels
# We'll simulate it with PIL's default font
try:
    # Try to load a nice pixel font if available, else default
    font = ImageFont.load_default()
    
    # Draw the lines
    d.text((2, 0), "Monkeypad", fill=(255, 255, 255), font=font)
    d.text((2, 12), "CPU: 12%  RAM: 45%", fill=(255, 255, 255), font=font)
    d.text((2, 22), "Rick Astley - Never Gon", fill=(255, 255, 255), font=font)
    
    # Scale it up 4x using Nearest Neighbor to keep the crisp pixel art look
    scaled_img = img.resize((512, 128), Image.Resampling.NEAREST)
    
    scaled_img.save('screenshots/oled.png')
    print("OLED screenshot generated at screenshots/oled.png")
except Exception as e:
    print(f"Error generating image: {e}")
