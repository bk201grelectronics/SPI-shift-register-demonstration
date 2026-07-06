# ESP32-S3 + 74HC595 SPI Demo (Wokwi)

This project demonstrates a simple **SPI-style output expansion** using an
ESP32-S3 and a 74HC595 shift register in Wokwi.

The ESP32 sends one byte, and the 74HC595 maps each bit to parallel outputs
`Q0` to `Q7`. In this simulation, only `Q0` and `Q1` are connected to LEDs.

## SPI Context (What this demo teaches)

**SPI (Serial Peripheral Interface)** is a synchronous protocol where:

- **MOSI** carries data from controller to peripheral
- **SCK** provides the clock for bit timing
- **MISO** carries return data (not used in this demo)
- **CS/SS** selects the target device

The 74HC595 is not a full SPI device, but it works very well with SPI signals:

- `DS` behaves like **MOSI**
- `SHCP` behaves like **SCK**
- `STCP` is a **latch** pulse (similar to a chip-select style update boundary)

So this is a practical, beginner-friendly SPI-style pattern: stream serial bits
quickly, then latch once to update outputs atomically.

## Hardware in Wokwi

- ESP32-S3 DevKitC-1
- 74HC595 shift register
- 2 LEDs
- 2 x 220 ohm resistors
- Half breadboard

## Wiring

| ESP32-S3 | 74HC595 | Purpose |
|---|---|---|
| GPIO11 | DS | Serial data (MOSI) |
| GPIO12 | SHCP | Shift clock (SCK) |
| GPIO10 | STCP | Latch / storage clock |
| 5V | VCC | Power |
| GND | GND | Ground |

Control pins:

- `OE -> GND` (active-low output enable)
- `MR -> 5V` (active-low reset held inactive)

LEDs:

- `Q0 -> resistor -> led2 anode`, cathode to GND
- `Q1 -> resistor -> led1 anode`, cathode to GND

## Data Mapping

Each transmitted byte controls outputs as:

`bit0->Q0, bit1->Q1, bit2->Q2, ... bit7->Q7`

Examples:

- `0b00000000` -> all outputs LOW
- `0b00000001` -> Q0 HIGH
- `0b00000010` -> Q1 HIGH
- `0b00000011` -> Q0 and Q1 HIGH

## Code Behavior

`sendToShiftRegister(value)` updates outputs in 3 steps:

1. `latch LOW`
2. `SPI.transfer(value)`
3. `latch HIGH`

This prevents partial visible updates while bits are shifting in.

The loop cycles every 1 second through:

1. Q0 ON
2. all OFF
3. Q1 ON
4. all OFF
5. Q0 + Q1 ON
6. all OFF

Serial output runs at `115200`.

## Run with PlatformIO + Wokwi

```bash
pio run
```

Then start the Wokwi simulation (using `diagram.json` + `wokwi.toml`) and open
the serial monitor.

Expected repeating output:

```txt
SPI 74HC595 test started
Q0 HIGH: LED1 ON
All outputs LOW: LEDs OFF
Q1 HIGH: LED2 ON
All outputs LOW: LEDs OFF
Q0 and Q1 HIGH: LED1 and LED2 ON
All outputs LOW: LEDs OFF
```

## Project Files

```txt
src/main.cpp    Main firmware logic
diagram.json    Wokwi circuit definition
wokwi.toml      Wokwi firmware/ELF mapping
platformio.ini  Board and build configuration
```
