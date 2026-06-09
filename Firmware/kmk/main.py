import board
import busio
import displayio
import terminalio
from adafruit_display_text import label
from kmk.kmk_keyboard import KMKKeyboard
from kmk.keys import KC
from kmk.scanners import DiodeOrientation
from kmk.modules.encoder import EncoderHandler
from kmk.extensions.peg_oled_display import Oled,OledDisplayMode,OledReactionType,OledData
# Seeed Studio XIAO RP2040 Pins
keyboard = KMKKeyboard()

# Configure the Matrix
keyboard.col_pins = (board.D0, board.D1, board.D2)
keyboard.row_pins = (board.D3, board.D4, board.D5)
keyboard.diode_orientation = DiodeOrientation.COL2ROW

# Configure the Encoder
encoder_handler = EncoderHandler()
encoder_handler.pins = ((board.D6, board.D7, None, False),)
keyboard.modules.append(encoder_handler)

# Configure the OLED Display (I2C)
i2c = busio.I2C(board.SCL, board.SDA)
displayio.release_displays()
oled_ext = Oled(
    OledData(
        corner_one_logo=OledReactionType.LAYER,
        corner_two_logo=OledReactionType.MACRO,
        corner_three_logo=OledReactionType.CAPS,
        corner_four_logo=OledReactionType.NUM,
    ),
    toDisplay=OledDisplayMode.TXT,
    flip=False
)
keyboard.extensions.append(oled_ext)

# Define Keymap
keyboard.keymap = [
    [
        KC.A,    KC.B,    KC.C,
        KC.D,    KC.E,    KC.F,
        KC.G,    KC.H,    KC.I,
    ]
]

# Encoder Map
encoder_handler.map = [ ((KC.VOLD, KC.VOLU),) ]

if __name__ == '__main__':     
    keyboard.go()
