# Arduino Flame MQ2 Detector

A fire and gas detection system using Arduino that combines flame detection (via IR sensor) and MQ2 gas sensing.

## Components

- Arduino (Uno, Nano, or similar)
- Flame sensor (IR-based)
- MQ2 gas sensor
- Green LED + resistor (normal/SAFE indicator)
- Red LED + resistor (alarm indicator)
- Built-in LED (on-board)

## Circuit Diagram

![Circuit Diagram](circuit_diagram.png)

## Pinout

| Pin | Component | Function |
|-----|-----------|----------|
| 2 | Flame sensor | Digital input (HIGH = fire detected when FLAME_ACTIVE_LOW=false, LOW when FLAME_ACTIVE_LOW=true) |
| A0 | MQ2 sensor | Analog input (gas concentration reading) |
| 7 | Green LED | SAFE status (ON = normal, blinks with red = both active) |
| 8 | Red LED | Alarm status (solid = gas only, blink = both/fire) |
| LED_BUILTIN | Built-in LED | Indicates alarm state |

## Operation

The system monitors two sensors and provides visual alerts via LEDs:

- **SAFE**: Green LED ON, all others OFF
- **Gas only**: Red LED solid ON, green OFF, built-in ON
- **Both fire + gas**: Both LEDs blink in unison
- **Fire only**: Red LED slow-blinks, green OFF, built-in ON

## Thresholds

- **Gas ON threshold**: 420 (analog value above which gas is considered "on")
- **Gas OFF threshold**: 380 (analog value below which gas is considered "off")
- **Flame active low**: `FLAME_ACTIVE_LOW = true` means flame detected when sensor reads LOW

## Serial Monitor

Open the Arduino Serial Monitor at 9600 baud to see real-time status:

```
Flame Sensor: NORMAL | MQ2 Value: 350 | Gas Status: NORMAL | System: SAFE
```

## Wiring Diagram

```
       Arduino
        |       |
      +-----+   +-----+
      |       |   |     |
   [Flame]   |---+---[ MQ2 ]
      |       |       VCC
      |       +-----+
      |       |
     GND      GND
        |
       GND

LEDs:
  - Green anode -> pin 7 (cathode to GND via resistor)
  - Red anode -> pin 8 (cathode to GND via resistor)
  - Built-in LED on pin 13 (no external resistor needed)
```

## Setup

1. Connect the flame sensor to Arduino pin 2 (VCC, GND, and signal to pin 2)
2. Connect the MQ2 sensor to Arduino A0 (VCC to 5V, GND to GND, A0 to signal)
3. Connect green LED anode to pin 7 (cathode to GND via 220Ω resistor)
4. Connect red LED anode to pin 8 (cathode to GND via 220Ω resistor)
5. Upload the sketch and open the Serial Monitor at 9600 baud