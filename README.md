# Monkeypad 

A custom 9-key macropad with an OLED screen, rotary encoder, and underglow LEDs.

## Pictures

### Images
* [3D Case Render](screenshots/case.png)
* [Schematic](screenshots/schematic.png)
* [PCB Layout (2D)](screenshots/pcb2d.png)
* [PCB 3D View](screenshots/pcb3d.png)


### 1. 3D Render of the case for the macropad, designed in openSCAD
![3D Case Render](screenshots/case.png)

### 2. Screenshot of the Schematic in KiCad
![Schematic](screenshots/schematic.png)

### 3. PCB Layout (2D)
![2D PCB Routing](screenshots/pcb2d.png)

### 4. PCB Layout (3d)
![PCB 3D View](screenshots/pcb3d.png)

## Mockups of the oled screen ui
Qemu supports rp2040 emulation but sadly it dosent support i2c devices so sadly i can only show mockups now
* ![OLED: PC Stats Screen](screenshots/oled_stats.png)
* ![OLED: MonkeyOS Menu](screenshots/oled_menu.png)
* ![OLED: Bongo Cat (Idle)](screenshots/oled_bongo_idle.png)
* ![OLED: Bongo Cat (Typing)](screenshots/oled_bongo_type.png)

## BOM

| Reference | Qty | Value | Footprint |
| :--- | :--- | :--- | :--- |
| D1-D9 | 9 | D1-D9 | Diode_THT:D_DO-35_SOD27_P7.62mm_Horizontal |
| D10-D18 | 9 | WS2812B | LED_SMD:LED_WS2812B_PLCC4_5.0x5.0mm_P3.2mm |
| J1 | 1 | J1 | Connector:FanPinHeader_1x04_P2.54mm_Vertical |
| SW1, SW2, SW4-SW9 | 8 | SW_Cherry_MX | Button_Switch_Keyboard:SW_Cherry_MX_1.00u_PCB |
| SW_ENC? | 1 | SW_ENC | Rotary_Encoder:RotaryEncoder_Alps_EC11E-Switch_Vertical_H20mm |
| U1 | 1 | U1 | footprints:XIAO-Generic-Hybrid-14P-2.54-21X17.8MM |

## Firmware features 
- Typing reactive bongo cat animation 
- PC now playing music and hw stats
- Volume control with visual feedback on the oled if its connected to the pc compenion app 

## Planned Features
- **RGB Lighting Integration:** Control the WS2812B underglow modes directly from the MonkeyOS OLED menu!
- **Playable OLED Games:** Adding simple mini-games like Dino Jump or Pong that you can play using the rotary encoder and keys.
- **Macro Layer Switching:** Switch the functionality of the 9 keys on-the-fly directly from the OLED screen.




## Also sorry about the low project wokatime, I couldnt make the kicad plugin work with kicad 10, so it didnt track my time doing the pcb design, but like a lot of pain went into cause kicad is kinda hard to deal with it tbh I hope it will meet all the criteria 
## The firmware is really basic, but i will add more when i will get the pcb and assemble it.

## Credits and acknowledgements

* **Bongo Cat Pixel Art:** The raw hex arrays for the 128x32 OLED Bongo Cat animation were extracted from the amazing [Rwarcards762 / lily58_bongocat](https://github.com/Rwarcards762/lily58_bongocat) repository! Thanks for providing such a clean and universally loved implementation of the pixel art.