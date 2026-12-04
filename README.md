# Goal-Oriented Wireless Status Updating: An ESP32-Based Experimental Testbed

A small hardware testbed for real-time remote tracking over Wi-Fi. Two ESP32 development boards exchange UDP status updates. The transmitter can generate a binary Markov source or measure the distance to an object using an HC-SR04 ultrasonic sensor. The receiver maintains the last successfully received measurement as its estimate.

The project illustrates how transmission scheduling can reduce communication while maintaining an accurate remote estimate. It is an educational prototype, not a statistically controlled research benchmark.

## System architecture

```text
HC-SR04 -> ESP32 transmitter -> Wi-Fi router -> ESP32 receiver
                  |                                  |
                  +-------- USB to laptop -----------+
```

![Assembled sensor prototype](Images/SensorPrototype.jpg)

The laptop is used for programming and collecting serial logs; it does not implement wireless scheduling.

## Scheduling policies

- **Always update:** transmit every valid measurement or every binary-source slot.
- **Periodic:** transmit every three slots (binary source).
- **Event-triggered:** transmit when the binary source differs from the last locally sent state or ten slots have elapsed since the last successful local send.
- **Error-based:** transmit when the measured distance differs from the last locally sent measurement by at least 3 cm, or when a refresh is due after ten slots. A valid initial measurement is sent immediately.

The symmetric binary source changes state with probability 0.2 per iteration. For physical sensing, the distance in centimeters is `0.0343 * echo_duration_us / 2`. The nominal delay between iterations is 1000 ms, plus sensing, processing and communication time. UDP does not guarantee delivery: the last locally sent value is not necessarily the receiver's current estimate. The receiver accepts only packets with increasing slot numbers, holding its estimate between receptions.

## Hardware and wiring

- Two ESP32-WROOM-32 development boards (ESP32 Dev Module in Arduino IDE).
- One HC-SR04 ultrasonic sensor, breadboard, jumper wires, two 2 kΩ resistors and one 1 kΩ resistor.
- Two USB data cables and a 2.4 GHz Wi-Fi network accessible to both boards.

Disconnect USB power before modifying the circuit. Verify the board labels and that VIN provides a suitable 5 V supply when USB-powered; this depends on the board design. Connect grounds together. **Do not connect the 5 V Echo signal directly to an ESP32 GPIO.**

| HC-SR04 | ESP32 transmitter |
| --- | --- |
| VCC | VIN / verified 5 V supply |
| GND | GND |
| TRIG | GPIO 25 (D25) |
| ECHO | GPIO 26 (D26), through the divider below |

```text
ECHO --- 2 kΩ ---+--- GPIO 26
                 |
                2 kΩ
                 |
                1 kΩ
                 |
                GND
```

The nominal divider output for a 5 V input is 5 × 3/(2 + 3) = 3 V. Verify the resistor values, connections and voltage before connecting the GPIO. A 3.3 V trigger was used in the working prototype; sensor variants may differ.

## Running the firmware

1. Install [Arduino IDE](https://www.arduino.cc/en/software/) and the [ESP32 Arduino board package](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html). Install the appropriate USB-to-UART driver if necessary (the prototype used CP2102).
2. Select `ESP32 Dev Module` and the corresponding COM port. Identify each board by its physical connection rather than assuming COM numbers.
3. For the physical prototype, first upload `PhysicalSensor/DistanceMeasurement/DistanceMeasurement.ino` to test the sensor locally at 115200 baud. Move a flat object in front of it and observe the distance.
4. Open the appropriate receiver sketch (`MarkovSource/Receiver` or `PhysicalSensor/DistanceReceiver`). Replace the Wi-Fi placeholders locally, upload, open Serial Monitor at 115200 baud and note the receiver IP address.
5. Open one corresponding transmitter sketch, configure the same Wi-Fi network and replace the example `receiverIP` with the receiver's actual IP address. Both programs use UDP port 5000. Upload to the other board. Do not mix the binary and distance receivers.
6. Reset the receiver before starting a fresh transmitter run so the slot counters are consistent. If Wi-Fi reconnection changes the receiver IP, update the transmitter configuration.
7. Observe both serial logs. For error-based updating, hold an object still, then move it. Updates should be triggered by changes or the refresh interval (subject to valid measurements and network delivery).

**Keep Wi-Fi credentials out of Git and GitHub.** Edit private copies outside the public repository, or use an ignored local configuration. The published sketches contain only placeholders.

## Experimental results

### Binary source

The included raw serial logs (`Results/MarkovSource`) were collected from the event-triggered implementation. The evaluation uses slots 1–58. Slot 59 is excluded because the collection ended before its reception could be established.

| Metric | Observed value |
| --- | ---: |
| Evaluated slots | 58 |
| Attempted updates | 11 |
| Accepted updates | 11 |
| Average absolute estimation error | 0 |
| Transmission rate | 18.97% |
| Observed delivery ratio | 100% |

### Physical distance tracking

![Transmitter and receiver serial logs](Images/DistanceTracking.png)

![Distance trajectory](Images/DistanceTrajectory.png)

The trajectory is manually transcribed from the serial monitor screenshot (slots 162–174); slot 160 supplies the initial held estimate. The corresponding data are in `Results/PhysicalSensor/ObservedSlots.csv`.

| Metric | Observed value |
| --- | ---: |
| Evaluated slots | 13 |
| Attempted / accepted updates | 9 / 9 |
| Average absolute estimation error | 0.20 cm |
| Maximum absolute estimation error | 1.72 cm |
| Transmission reduction vs. one update per slot | 30.77% |

Both evaluations assume that accepted packets arrive within their generation slot. The distance error is relative to the measured sensor value, not independent physical ground truth. These short traces demonstrate functionality; they do not establish general performance, timing guarantees or a controlled comparison across policies.

## Python data collection and evaluation

The original Python programs support the **binary periodic and event-triggered** logs. The always-update firmware uses a different log format, and the evaluation script expects integer source states rather than floating-point distances. The physical example above was reconstructed separately.

Install the dependency from the repository root:

```powershell
python -m pip install -r Python/requirements.txt
```

To reproduce the included binary-source result without any hardware:

```powershell
cd Results/MarkovSource
python ../../Python/PerformanceEvaluation.py
```

To collect new binary-source data, close the Arduino Serial Monitors, set the correct transmitter and receiver COM ports in `Python/DataCollection.py`, and run it from a new working directory. It records for 60 seconds and overwrites `Source.txt` and `Receiver.txt` in that directory. Opening serial ports may reset the boards; check that the recorded slots belong to the same run and the receiver starts with a known estimate. Adjust `startSlot` and `endSlot` in the evaluation script for the valid observation window. The script assumes consecutive source slots, a known initial estimate and at least one transmission. It does not measure packet latency.

## Repository structure

- `MarkovSource/` — binary-source transmitters and receiver.
- `PhysicalSensor/` — local measurement, always-update and error-based transmitters, distance receiver.
- `Python/` — original data collection and binary-source evaluation scripts.
- `Results/` — raw binary-source logs and screenshot-derived distance data.
- `Images/` — prototype photograph, serial output and distance trajectory.

## Scope and implementation notes

This prototype uses an elementary threshold rule rather than an optimized scheduling policy. No acknowledgment mechanism is implemented. No-echo measurements are skipped, and the slot counter still advances. The Wi-Fi connection loop can wait indefinitely if credentials are incorrect. Reconstructed earlier sketches and Python scripts follow the implementations used during development; the packaged firmware has not been recompiled or flashed after replacing local network settings. The included binary-source evaluation has been rerun on the supplied data.
