# ESP32 Ultrasonic & OLED Distance Monitor

An ESP32 rangefinder using an ultrasonic sensor, SH1106 128x64 I2C OLED display, and a passive buzzer for proximity-proportional audio alerts.

## Demo

- **Photo:** `TODO: add hardware setup photo in media/`
- **Video:** `TODO: video link` (YouTube upload pending)

## Overview

The firmware measures distance using a 10 µs ultrasonic trigger pulse on `GPIO 5` and measures the echo pulse width on `GPIO 18` (`30 ms` timeout). Distance in centimeters is rendered in real time on an SH1106 128x64 I2C OLED (`0x3C`) using the `U8g2` library (`"ESP32 RANGEFINDER"`), and printed to Serial at `115200` baud. When an object is within `0–50 cm`, a passive buzzer on `GPIO 19` emits proximity-scaled tones (`1000–2500 Hz`, `30–200 ms`).

## Components

| Component | Details / Value | Notes |
| :--- | :--- | :--- |
| Microcontroller | ESP32 Dev Board | <!-- TODO: exact board model --> |
| Ultrasonic Sensor | Ultrasonic distance sensor | 10 µs trigger / echo <!-- TODO: exact module & 5V-to-3.3V echo level shifting/divider details --> |
| OLED Display | SH1106 128x64 I2C OLED (`0x3C`) | Driven via `U8g2lib` (`U8G2_SH1106_128X64_NONAME_F_HW_I2C`) |
| Audio Output | Passive Buzzer | Driven via `tone()` on `GPIO 19` |

## Wiring

Pin mapping extracted directly from [Distance_Detection_Code.ino](src/Distance_Detection_Code/Distance_Detection_Code.ino):

| Signal / Part | Code Identifier | ESP32 GPIO | Direction | Notes |
| :--- | :--- | :--- | :--- | :--- |
| OLED SDA | `Wire.begin(21, 22)` | `GPIO 21` | I2C Data | I2C address `0x3C` |
| OLED SCL | `Wire.begin(21, 22)` | `GPIO 22` | I2C Clock | I2C address `0x3C` |
| Ultrasonic Trigger | `trigPin` | `GPIO 5` | Output | 10 µs HIGH pulse |
| Ultrasonic Echo | `echoPin` | `GPIO 18` | Input | `pulseIn(..., HIGH, 30000)` |
| Passive Buzzer | `buzzerPin` | `GPIO 19` | Output (`tone`) | Active when `0 < distanceCm <= 50` |

<!-- TODO: add full wiring diagram / schematic and power/voltage-divider notes in docs/ -->

## How It Works

```mermaid
flowchart TD
    A["setup(): Serial 115200, Wire(21,22), u8g2.begin() at 0x3C"] --> B["Trigger 10us pulse on GPIO 5, read echo on GPIO 18 (30ms timeout)"]
    B --> C["distanceCm = (duration * 0.0343) / 2"]
    C --> D{"0 < distanceCm <= 50?"}
    D -- Yes --> E["Map distance (2..50 cm) -> 2500..1000 Hz, 30..200 ms tone on GPIO 19"]
    D -- No --> F["noTone(GPIO 19)"]
    E --> G{"distanceCm <= 0 or > 400?"}
    F --> G
    G -- Yes --> H["OLED: 'Out of Range'"]
    G -- No --> I["OLED: '<distanceCm> cm'"]
    H --> J["u8g2.sendBuffer(), delay(100)"]
    I --> J
    J --> B
```

## Challenges and What I Learned

<!-- TODO: add notes on SH1106 vs SSD1306 controller selection and ultrasonic echo timeout tuning -->

## Results

- Displays live distance readings (`cm`) or `"Out of Range"` (`<= 0` or `> 400 cm`) on the SH1106 OLED and scales buzzer pitch/duration within `50 cm`.
<!-- TODO: add YouTube demo link and test notes -->

## How to Build / Run

1. Install **Arduino IDE** with the **ESP32** board package.
2. Install the **U8g2** library (`U8g2lib.h`) via the Arduino Library Manager.
3. Open `src/Distance_Detection_Code/Distance_Detection_Code.ino`.
4. Select your ESP32 board and COM port, then click **Upload**.
5. Open Serial Monitor at `115200` baud to view `Distance: <val> cm` logs.

## Future Improvements

- Clamp `map()` inputs (`constrain((int)distanceCm, 2, 50)`) before mapping buzzer frequency/duration.
- Replace `delay(100)` with non-blocking `millis()` timing.
- Add median/moving-average filtering to smooth noisy echo readings.

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE) for details.
