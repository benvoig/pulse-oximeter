# Low-Cost Pulse Oximeter

A proof-of-concept, budget pulse oximeter (≈ £60 in parts) built around an **Arduino Nano 33 IoT**. It measures **blood-oxygen saturation (SpO₂)** and **heart rate**, shows them on a 2-digit 7-segment display, and streams the readings to **MATLAB for live plotting**.

Designed for aspiring athletes who want to monitor exertion and recovery without buying clinical equipment.
*DAPP1 Design Challenge · Imperial College London · June 2025*

![Breadboard prototype](images/breadboard_prototype.png)

## Highlights

- **Real-time SpO₂ and heart rate** from a reflective optical sensor (MAX30101 + MAX32664 biometric hub) over I²C
- **Multiplexed 2-digit 7-segment display**: both digits share the same 7 segment pins and are switched on alternately fast enough to look continuous
- **One-button UI**: press to toggle between heart rate and SpO₂, with an LED showing the current mode and edge-detection debouncing
- **Data-quality filtering**: only readings with sensor confidence > 90 % are streamed
- **Live MATLAB dashboard** fed by a simple CSV serial protocol
- **Sustainable enclosure** made from salvaged plywood and acrylic from Imperial's Hackspace

## How it works

The sensor works in **reflection mode**: it shines red and infrared light into the fingertip and measures how much is reflected back. Oxygenated and deoxygenated haemoglobin absorb the two wavelengths differently, which gives SpO₂. The pulsing of arterial blood gives the heart rate.

```mermaid
flowchart LR
    S["MAX30101 + MAX32664<br/>optical sensor"] -- I²C --> A["Arduino Nano 33 IoT"]
    B["Push button"] --> A
    A --> D["2-digit 7-segment display"]
    A --> L["Mode LED<br/>(on = SpO₂)"]
    A -- "Serial CSV: SpO2,HR" --> M["MATLAB live plot"]
```

## Hardware

| Component | Notes |
|---|---|
| Arduino Nano 33 IoT | Main controller |
| SparkFun Pulse Oximeter & Heart Rate Sensor | MAX30101 optical sensor + MAX32664 hub, I²C |
| 2-digit common-pin 7-segment display | Multiplexed |
| Push button, LED, resistors | UI and current limiting |
| Mini breadboard, jumper wires | Prototype wiring |

### Pin map

| Function | Arduino pin |
|---|---|
| Segments a–g (shared by both digits) | D2–D8 |
| Digit 1 (tens) enable | D13 |
| Digit 2 (ones) enable | D10 |
| Mode button (internal pull-up) | A1 |
| Mode LED | D11 |
| Sensor MFIO | 14 |
| Sensor RESET | A6 |
| Sensor SDA / SCL | A4 / A5 |

![Circuit schematic](images/circuit_schematic.png)

## Firmware

[`firmware/pulse_oximeter/pulse_oximeter.ino`](firmware/pulse_oximeter/pulse_oximeter.ino)

<img src="images/firmware_flowchart.png" alt="Firmware flowchart" width="380" align="right">

Each pass of the main loop:

1. Checks the button for a **falling edge** (HIGH → LOW) and toggles between heart-rate and SpO₂ mode
2. Reads the latest SpO₂, heart rate and confidence from the sensor hub
3. Prints `SpO2,HR` over serial **only if** confidence > 90 % and both values are non-zero
4. Splits the value into tens and ones and **multiplexes** the two digits (5 ms each) for ~2 s before the next reading

Pin numbers live in arrays (`segmentPins[]`, `digitPins[]`), so rewiring during prototyping only meant changing one line.

<br clear="right">

## Live plotting (MATLAB)

[`matlab/live_plot.m`](matlab/live_plot.m) opens the serial port, parses each `SpO2,HR` line with `sscanf`, ignores invalid or zero readings, and updates a rolling 100-sample plot.

![Live plot of SpO2 and heart rate on test day](images/live_plot.png)

*Test day, 18 June 2025: SpO₂ stays at 98–99 % while heart rate varies between ~58 and 78 bpm.*

## Enclosure

The case uses a tongue-and-groove sliding acrylic lid, so the circuit stays visible and easy to fix. It was made from salvaged laser-cut plywood, and hot glue was chosen so parts can be reheated and repaired. Technical drawings were made in Fusion 360.

![Annotated enclosure](images/enclosure_annotated.png)
![Enclosure front and back](images/enclosure_front_back.png)

## Getting started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software), then add:
   - Board: **Arduino SAMD Boards** (for the Nano 33 IoT), via Boards Manager
   - Library: **SparkFun Bio Sensor Hub Library**, via Library Manager
2. Wire the circuit using the pin map above.
3. Open `firmware/pulse_oximeter/pulse_oximeter.ino` and upload it to the board.
4. Place a finger on the sensor. Open Serial Monitor at **115200 baud** to see the `SpO2,HR` lines.
5. *(Optional)* Close Serial Monitor, set `PORT` in `matlab/live_plot.m` (use `serialportlist()` to find it), and run the script.

## Limitations and next steps

- **Display capped at 99**: heart rate during exercise often goes above 99 bpm, so a third digit is needed (the MATLAB plot is not capped).
- **Wired**: the Nano 33 IoT has on-board Wi-Fi/BLE, so the obvious next step is wireless streaming to a phone app.
- **Dropped readings are discarded**, so the time between plotted points isn't constant. Logging timestamps would show when the sensor lost contact.
- **Prototype build**: a PCB, a battery and a smaller wearable enclosure would make it usable during training.

## Team and my role

Group project with Group 6 of the DAPP1 Design Challenge, Imperial College London (2025).

**My role (Benjamin Voignac):**
- Led the team and coordinated hardware, software, CAD, testing and delivery
- Developed the embedded firmware and integrated it with the electronics (sensor, multiplexed display, button/LED interface)

## License

[MIT](LICENSE)
