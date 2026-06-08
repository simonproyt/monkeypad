import pcbnew

board = pcbnew.LoadBoard("pcb/pcb/pcb.kicad_pcb")

coords = {}
for fp in board.GetFootprints():
    ref = fp.GetReference()
    pos = fp.GetPosition()
    coords[ref] = (pos.x / 1000000.0, pos.y / 1000000.0)

for ref, (x, y) in sorted(coords.items()):
    print(f"{ref}: {x}, {y}")
