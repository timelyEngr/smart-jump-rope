# Smart jump rope

A battery-powered jump rope handle displays elapsed workout time and a time-based calorie estimate. The prototype brings the controller, display and battery into one handle.

<table><tr><td><img src="images/handles.png" height="270" alt="CAD model of both handles"></td><td><img src="images/interior.png" height="270" alt="Handle shell interior"></td><td><img src="images/electronics.png" height="270" alt="Electronics during bench testing"></td></tr></table>

## Project scope

This was a team engineering project in fall 2025. My contributions included modeling the handles in Onshape, selecting components, programming the Nano-compatible board, soldering connections and assembling the prototype. The team printed the handles and demonstrated the assembled device. The CAD views and bench photo come from the team presentation.

## Two-button timer

The [two-button sketch](jump_rope_buttons/jump_rope_buttons.ino) reconstructs the code pictured in the team’s final report. It starts stopped. The SSD1306 OLED shows elapsed time and an estimate of 10 calories per active minute. It does not measure energy expenditure or count jumps.

| Control | Behavior |
| --- | --- |
| D2 to GND | Tap to start, pause or resume timing. |
| D3 to GND | Hold for at least two seconds to stop and clear both readings. A shorter press leaves the timer alone. |

### What survived

- [Code screenshot 1](evidence/code-1.png) shows the initial stopped state and two pull-up inputs.
- [Code screenshot 2](evidence/code-2.png) shows the pause logic and the 2,000 ms reset condition.
- [Code screenshot 3](evidence/code-3.png) shows the elapsed time and calorie calculation.

The screenshots omit the pin definitions and lines 44–47. The schematic shows D2 and D3 but does not identify which switch starts the timer. The pin order and resume calculation are inferred. The code stops timing without switching off board power. The [separate automatic timer](sketch_time_jumprope/sketch_time_jumprope.ino) is preserved unchanged.

The reconstruction passed simulated button checks on a desktop. Nano compilation, physical switch bounce and the final pin assignments remain unverified.

## Design drawings

[Overall sketch](drawings/jump-rope-sketch.png) · [Internal layout](drawings/handle-internals-sketch.png) · [6.1-inch handle](drawings/handle-6-1-in.png) · [170 mm concept](drawings/handle-170-mm.png)

The drawings show different design iterations. The four STL parts correspond to the approximately 155 mm version.

### Original design schematic

![Nano, OLED and two switches](drawings/jump-rope-schematic.png)

This is a historical design reference. The drawing shows 5 V at VIN, while the report describes a 3.7 V battery. The final power circuit is unconfirmed. Verify power requirements separately before connecting any supply.

## Open the prototype files

1. Open only one sketch folder at a time in Arduino IDE. Install Adafruit GFX Library and Adafruit SSD1306 with their dependencies through Library Manager.
2. Select the matching Nano board and processor. Verify the sketch before uploading. Check the display model, resolution and I²C address against the connected hardware.
3. Open the four [STL parts](models/) in a CAD viewer. STL files lack unit metadata. The original coordinates are consistent with meters, with a handle length of about 155 mm. Check scale in the slicer before printing.

## Bench test

Tap D2, wait six seconds and tap D2 again. Expect about 1.0 estimated calorie. Check that both readings stay fixed. Tap D2 to resume. Briefly tap D3 and confirm that timing continues. Hold D3 for just over two seconds, release it and verify that the timer stays stopped at zero.
