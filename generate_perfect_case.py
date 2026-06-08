import pcbnew

board = pcbnew.LoadBoard("PCB/pcb.kicad_pcb")

# Find the absolute bounding box of ALL items (tracks, footprints, zones)
bbox = board.ComputeBoundingBox()
min_x = bbox.GetLeft() / 1000000.0
min_y = bbox.GetTop() / 1000000.0
max_x = bbox.GetRight() / 1000000.0
max_y = bbox.GetBottom() / 1000000.0

pcb_width = max_x - min_x + 1
pcb_length = max_y - min_y + 1
center_x = (min_x + max_x) / 2.0
center_y = (min_y + max_y) / 2.0

scad = f"""// 100% Custom Macropad Case (Friction / Sandwich Mount)
// Auto-generated  to perfectly match your PCB layout!

// ================= VARIABLES =================
pcb_width = {pcb_width:.2f}; 
pcb_length = {pcb_length:.2f};     
case_thickness = 12; 
plate_thickness = 3; 
wall_thickness = 4;

$fn=60;

// ================= MODULES =================

module bottom_case() {{
    difference() {{
        // Main block
        translate([-pcb_width/2 - wall_thickness, -pcb_length/2 - wall_thickness, 0])
            cube([pcb_width + wall_thickness*2, pcb_length + wall_thickness*2, case_thickness]);
            
        // Hollow center for PCB to drop into
        translate([-pcb_width/2, -pcb_length/2, 1.5])
            cube([pcb_width, pcb_length, case_thickness]);
            
        // USB Port Cutout (Top Edge - approximated based on center)
        translate([-10, -pcb_length/2 - wall_thickness - 1, 3])
            cube([20, wall_thickness + 2, 8]);
            
        // Mounting Screws (Outside PCB area) - Heatset insert holes (4.7mm diameter)
        hole_dist_x = pcb_width/2 + 2;
        hole_dist_y = pcb_length/2 + 2;
        for (x = [-hole_dist_x, hole_dist_x]) {{
            for (y = [-hole_dist_y, hole_dist_y]) {{
                translate([x, y, -1])
                    cylinder(r=2.35, h=case_thickness + 2); // 4.7mm diameter for heatset inserts
            }}
        }}
    }}
    
    // An inner lip for the PCB to rest on
    difference() {{
        translate([-pcb_width/2, -pcb_length/2, 1.5])
            cube([pcb_width, pcb_length, 2.5]);
            
        translate([-pcb_width/2 + 2, -pcb_length/2 + 2, 1])
            cube([pcb_width - 4, pcb_length - 4, 4]);
    }}
}}

module top_plate() {{
    difference() {{
        // Main Plate
        translate([-pcb_width/2 - wall_thickness, -pcb_length/2 - wall_thickness, 0])
            cube([pcb_width + wall_thickness*2, pcb_length + wall_thickness*2, plate_thickness]);
            
"""

# Process footprints
for fp in board.GetFootprints():
    ref = fp.GetReference()
    pos = fp.GetPosition()
    x = pos.x / 1000000.0 - center_x
    y = pos.y / 1000000.0 - center_y
    
    if ref.startswith("SW") and ref != "SW_ENC1":
        # 14x14mm square cutout for MX switches
        scad += f"        // Cutout for {ref}\n"
        scad += f"        translate([{x:.2f} - 7, {y:.2f} - 7, -1])\n"
        scad += f"            cube([14, 14, plate_thickness + 2]);\n\n"
        
    elif ref == "SW_ENC1":
        # 7mm circular hole for encoder shaft
        scad += f"        // Cutout for Encoder {ref}\n"
        scad += f"        translate([{x:.2f}, {y:.2f}, -1])\n"
        scad += f"            cylinder(r=4, h=plate_thickness + 2);\n\n"
        
    elif ref == "J1":
        # OLED Cutout (guessing dimensions based on header)
        # J1 header is usually centered on the screen, but maybe not exactly
        # Let's make a generous 28x15mm cutout
        scad += f"        // Cutout for OLED Screen ({ref})\n"
        scad += f"        translate([{x:.2f} - 14, {y:.2f} - 7.5, -1])\n"
        scad += f"            cube([28, 15, plate_thickness + 2]);\n\n"
        
    elif ref == "U1":
        # XIAO microcontroller cutout so it isn't crushed
        scad += f"        // Cutout for XIAO ({ref})\n"
        scad += f"        translate([{x:.2f} - 11, {y:.2f} - 12, -1])\n"
        scad += f"            cube([22, 24, plate_thickness + 2]);\n\n"

scad += """        // Mounting Screws - Clearance holes (3.4mm diameter)
        hole_dist_x = pcb_width/2 + 2;
        hole_dist_y = pcb_length/2 + 2;
        for (x = [-hole_dist_x, hole_dist_x]) {
            for (y = [-hole_dist_y, hole_dist_y]) {
                translate([x, y, -1])
                    cylinder(r=1.7, h=plate_thickness + 2); // 3.4mm diameter
            }
        }
    }
}

part = "all";

if (part == "all") {
    // Bottom Case 
    color([1, 1, 1, 0.5]) bottom_case();

    // Top Plate 
    color([0.2, 0.2, 0.2, 0.8])
        translate([0, 0, case_thickness + 5]) 
            top_plate();
} else if (part == "bottom") {
    bottom_case();
} else if (part == "top") {
    top_plate();
}
"""

with open("CAD/case.scad", "w") as f:
    f.write(scad)

print("Perfect case generated!")
