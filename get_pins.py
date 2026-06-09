import pcbnew
board = pcbnew.LoadBoard("PCB/pcb.kicad_pcb")
for fp in board.GetFootprints():
    if fp.GetReference() == "U1": # XIAO
        print("XIAO Pins:")
        for pad in fp.Pads():
            print(f"Pin {pad.GetName()}: {pad.GetNetname()}")
 