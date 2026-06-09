import pcbnew
board = pcbnew.LoadBoard("PCB/pcb.kicad_pcb")
for fp in board.GetFootprints():
    ref = fp.GetReference()
    if ref.startswith("SW") or ref == "SW_ENC1":
        print(f"{ref} Pins:")
        for pad in fp.Pads():
            print(f"  Pad {pad.GetName()}: {pad.GetNetname()}")
