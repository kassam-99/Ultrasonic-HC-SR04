# HC-SR04 Ultrasonic Sensor Sketches

Three standalone Arduino sketches for measuring distance with the HC-SR04
ultrasonic sensor, from a minimal readout to a version with running
statistics, for both classic Arduino (Uno) and ESP32 boards.

Each sketch lives in its own folder (required by the Arduino IDE, which
compiles every `.ino` in a sketch folder together and expects the folder
name to match the sketch name). Open the folder of the variant you want.

## Sketches

| Sketch | Target board | Description |
|---|---|---|
| `Ultrasonic_Simple/Ultrasonic_Simple.ino` | Arduino Uno (5V AVR) | Minimal example: one distance reading every 500 ms. |
| `Ultrasonic_Advanced_Arduino/Ultrasonic_Advanced_Arduino.ino` | Arduino Uno (5V AVR) | Distance readings plus min/max/average statistics printed every 10 valid readings. |
| `Ultrasonic_Advanced_ESP32/Ultrasonic_Advanced_ESP32.ino` | ESP32 dev module | Same statistics idea with compact one-line `printf` output. |

## Hardware

- HC-SR04 ultrasonic distance sensor (4 pins: VCC, TRIG, ECHO, GND)
- Arduino Uno **or** ESP32 development board
- Jumper wires; for ESP32 additionally two resistors for a voltage divider
  (e.g. 1 kΩ + 2 kΩ), or a 3.3V-compatible module (HC-SR04P / RCWL-1601)

### Parts

<table>
  <tr>
    <td align="center" valign="top" width="25%"><img src="docs/components/hcsr04.jpg" width="200" alt="HC-SR04 ultrasonic sensor"><br><b>HC-SR04</b><br>Distance sensor</td>
    <td align="center" valign="top" width="25%"><img src="docs/components/arduino_uno.jpg" width="200" alt="Arduino Uno R3"><br><b>Arduino Uno</b><br>Board for the two Uno sketches</td>
    <td align="center" valign="top" width="25%"><img src="docs/components/esp32.jpg" width="200" alt="ESP32 dev board"><br><b>ESP32 dev board</b><br>Board for <code>Ultrasonic_Advanced_ESP32</code></td>
    <td align="center" valign="top" width="25%"><img src="docs/components/resistors.jpg" width="200" alt="Through-hole resistors"><br><b>Resistors</b><br>1 kΩ and 2 kΩ divider for ECHO, ESP32 only</td>
  </tr>
</table>

The photos show the type of part, not this exact build. Credits: [docs/CREDITS.md](docs/CREDITS.md).

### Wiring — Arduino Uno (`Ultrasonic_Simple`, `Ultrasonic_Advanced_Arduino`)

| HC-SR04 pin | Uno pin |
|---|---|
| VCC | 5V |
| TRIG | A4 |
| ECHO | A5 |
| GND | GND |

**Wiring picture**

![HC-SR04 to Arduino Uno wiring](docs/wiring_uno.png)

**Schematic**

![HC-SR04 to Arduino Uno wiring, schematic](docs/schematic_uno.svg)

A4/A5 are used as ordinary digital pins here. Note they are also the Uno's
I2C pins (SDA/SCL), so don't combine these sketches with I2C devices
without moving the sensor to other pins (change `TRIG_PIN` / `ECHO_PIN`).

### Wiring — ESP32 (`Ultrasonic_Advanced_ESP32`)

| HC-SR04 pin | ESP32 pin |
|---|---|
| VCC | 5V (VIN) |
| TRIG | GPIO 18 |
| ECHO | GPIO 19 — **through a voltage divider, see warning** |
| GND | GND |

**Wiring picture**

![HC-SR04 to ESP32 wiring with voltage divider](docs/wiring_esp32.png)

**Schematic**

![HC-SR04 to ESP32 wiring with voltage divider, schematic](docs/schematic_esp32.svg)

> **Warning — 5V echo signal:** The HC-SR04 drives its ECHO output at 5V,
> but ESP32 GPIOs are 3.3V and not 5V-tolerant. Connect ECHO to GPIO 19
> through a voltage divider (e.g. ECHO → 1 kΩ → GPIO 19, with 2 kΩ from
> GPIO 19 to GND, giving ~3.3V), or use a 3.3V-capable module such as the
> HC-SR04P or RCWL-1601. TRIG is fine driven directly: the sensor accepts
> a 3.3V trigger pulse.

## Usage

1. Open the sketch folder in the Arduino IDE and select your board/port.
2. Upload, then open the Serial Monitor at:
   - **9600 baud** for the two Uno sketches
   - **115200 baud** for the ESP32 sketch
3. Expected output:

```
Distance: 23.45 cm
Distance: 23.51 cm
...
```

The advanced sketches also print statistics every 10 valid readings
(count, min, max, average). When no echo is received or the reading is
outside the sensor's range, the sketches print an out-of-range message
instead of a bogus `0.00 cm` reading.

## Sensor limits

- Range: about **2 cm to 400 cm** (readings outside this are rejected)
- Beam: roughly a **15° cone** — nearby off-axis objects can still reflect
- Works best on flat, hard surfaces facing the sensor; soft, angled, or
  very small targets absorb/deflect the ping and may read as out of range
- Speed of sound is assumed at ~343 m/s (20 °C air); readings drift
  slightly with temperature
- Keep at least ~60 ms between pings (these sketches wait 500 ms) so a
  late echo from one ping isn't picked up by the next

## Photos

Wiring pictures, schematics and part photos are in `docs/`. Photos of the real build go in `docs/photos/`.

<!-- Drop photos of your build into docs/photos/ and uncomment:
![Assembled build](docs/photos/build.jpg)
-->

## Troubleshooting

| Symptom | Likely cause / fix |
|---|---|
| Constant `Out of range / no echo` | Check wiring (TRIG/ECHO swapped is common); make sure VCC is 5V — the standard HC-SR04 is unreliable powered at 3.3V. |
| ESP32 never sees an echo | ECHO divider wrong or missing; verify ~3.3V at GPIO 19 during an echo, and that you used GPIO 18/19 as in the sketch. |
| Readings stuck / very slow loop | On modified copies without a `pulseIn` timeout, a missing echo blocks up to 1 s per reading. These sketches use a 30 ms timeout (`PULSE_TIMEOUT_US`). |
| Random spikes or jitter | Off-axis reflections inside the 15° cone, soft/angled target, or pinging faster than ~60 ms; increase `READ_INTERVAL_MS` and aim at a flat surface. |
| Garbage in Serial Monitor | Wrong baud rate — 9600 for Uno sketches, 115200 for ESP32. |
| Nothing on A4/A5 (Uno) | Another library is claiming the I2C pins; move `TRIG_PIN`/`ECHO_PIN` to free digital pins. |

---

Built by **Kassam Dakhlalah** - Robotics & AI Developer, Dubai UAE. 
Portfolio: **[kassam-dakhlalah.com](https://kassam-dakhlalah.com)** | [CV](https://kassam-dakhlalah.com/assets/Kassam-Dakhlalah-CV.pdf)
