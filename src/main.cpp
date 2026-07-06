#include <Arduino.h>
#include <SPI.h>

/*
  ESP32-S3 -> 74HC595 shift register LED demo

  Goal:
    Use the ESP32-S3 hardware SPI peripheral to send one byte to a 74HC595
    shift register. The 74HC595 converts that serial byte into eight parallel
    outputs, Q0-Q7.

  This circuit:
    Only Q0 and Q1 are connected to LEDs. The loop demonstrates:
    - Q0 high
    - all outputs low
    - Q1 high
    - all outputs low
    - Q0 and Q1 high
    - all outputs low

  Important 74HC595 idea:
    Data is shifted into the chip first, but the visible output pins do not
    update until the latch pin is pulsed HIGH.

  SPI direction:
    The 74HC595 only receives data. It does not send data back to the ESP32,
    so the SPI MISO pin is unused.
*/

// ESP32-S3 pins connected to the 74HC595 serial interface:
//   GPIO11 -> DS   / SER  / serial data input
//   GPIO12 -> SHCP / SRCLK / shift register clock
//   GPIO10 -> STCP / RCLK  / storage register clock, also called latch
#define SPI_MOSI_PIN 11
#define SPI_SCK_PIN 12
#define SPI_LATCH_PIN 10

/*
  74HC595 output bits

  bit 0 -> Q0
  bit 1 -> Q1
  bit 2 -> Q2
  bit 3 -> Q3
  bit 4 -> Q4
  bit 5 -> Q5
  bit 6 -> Q6
  bit 7 -> Q7

  If LED1 is connected to Q0:
    0b00000001 turns LED1 ON

  If LED2 is connected to Q1:
    0b00000010 turns LED2 ON

  If both LEDs are connected:
    0b00000011 turns LED1 and LED2 ON

  Wokwi labels in diagram.json:
    Q0 drives led2 through r1
    Q1 drives led1 through r2
*/

// Output byte patterns sent to the 74HC595.
// Each bit controls one output pin on the shift register.
const uint8_t ALL_OFF = 0b00000000;
const uint8_t LED1_ON = 0b00000001;  // Q0 HIGH
const uint8_t LED2_ON = 0b00000010;  // Q1 HIGH
const uint8_t BOTH_ON = 0b00000011;  // Q0 and Q1 HIGH

/*
  Send one byte to the 74HC595 and publish it to Q0-Q7.

  value:
    The 8-bit output pattern. Bit 0 controls Q0, bit 1 controls Q1, and so on.

  Latch sequence:
    1. LOW  -> prepare the chip to receive a new byte without changing outputs.
    2. SPI.transfer(value) -> shift 8 serial bits into the chip.
    3. HIGH -> copy the shifted byte to the visible output pins.
*/
void sendToShiftRegister(uint8_t value) {
  // Keep the current output pins unchanged while new bits are being sent.
  digitalWrite(SPI_LATCH_PIN, LOW);

  // Send 8 bits through DS. The SPI clock pushes the bits in one by one.
  SPI.transfer(value);

  // Copy the received byte to Q0-Q7. This is when the LEDs update.
  digitalWrite(SPI_LATCH_PIN, HIGH);
}

void setup() {
  Serial.begin(115200);

  // Keep the 74HC595 outputs stable until the first byte is ready.
  pinMode(SPI_LATCH_PIN, OUTPUT);
  digitalWrite(SPI_LATCH_PIN, HIGH);

  /*
    SPI.begin(SCK, MISO, MOSI, CS)

    SCK  = GPIO12 -> SHCP on 74HC595
    MOSI = GPIO11 -> DS on 74HC595
    CS   = GPIO10 -> STCP/latch on 74HC595

    MISO is -1 because the 74HC595 does not send data back.
  */
  SPI.begin(SPI_SCK_PIN, -1, SPI_MOSI_PIN, SPI_LATCH_PIN);

  Serial.println("SPI 74HC595 test started");

  // Start with all outputs off.
  sendToShiftRegister(ALL_OFF);
}

void loop() {
  /*
    Repeat a simple LED pattern forever.

    Each call sends a complete 8-bit state to the shift register. Sending
    ALL_OFF between active states makes it easy to see each LED change.
  */
  Serial.println("Q0 HIGH: LED1 ON");
  sendToShiftRegister(LED1_ON);
  delay(1000);

  Serial.println("All outputs LOW: LEDs OFF");
  sendToShiftRegister(ALL_OFF);
  delay(1000);

  Serial.println("Q1 HIGH: LED2 ON");
  sendToShiftRegister(LED2_ON);
  delay(1000);

  Serial.println("All outputs LOW: LEDs OFF");
  sendToShiftRegister(ALL_OFF);
  delay(1000);

  Serial.println("Q0 and Q1 HIGH: LED1 and LED2 ON");
  sendToShiftRegister(BOTH_ON);
  delay(1000);

  Serial.println("All outputs LOW: LEDs OFF");
  sendToShiftRegister(ALL_OFF);
  delay(1000);
}
