**Test build.** The profiles slice cleanly, but parallel, mirror and backup modes and the new start G-code have not been confirmed on a real printer. Expect rough edges.

CraftyOrca is an unofficial build of OrcaSlicer for Craftbot Flow, Flow XL, Flow IDEX and Flow IDEX XL.

## Install
1. Download the `CraftyOrca_Windows_Installer` file below. It needs 64-bit Windows.
2. Run it. The installer isn't code-signed, so Windows may warn you about an unknown publisher.
3. Pick your Craftbot printer in the setup wizard.

It installs next to a regular OrcaSlicer and keeps its own settings, so import any presets you want to bring over.

## What's in it
- Craftbot Flow G-code flavor
- Printer, filament and process profiles for 0.25, 0.4, 0.6 and 0.8 mm nozzles
- Parallel, mirror and backup modes on the IDEX printers: right-click the IDEX icon beside the plate
- The second head preheats before its turn in two-material prints
- Sending prints to the printer over the network

## Before you print
- Check the start G-code against what you use now.
- Make the first parallel or mirror print small, watch the first layer, and stay near the power switch.

Report problems in this repository's Issues, not to the OrcaSlicer project. Include your printer model and the G-code or project file.
