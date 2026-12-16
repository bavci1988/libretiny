/* This file was auto-generated from t7-u-ipex.json using boardgen */

#pragma once

// clang-format off

// Pins
// ----
#define PINS_COUNT         18 // Total GPIO count
#define NUM_DIGITAL_PINS   18 // Digital inputs/outputs
#define NUM_ANALOG_INPUTS  5  // ADC inputs
#define NUM_ANALOG_OUTPUTS 9  // PWM & DAC outputs
#define PINS_GPIO_MAX      22 // Last usable GPIO number

// SPI Interfaces
// --------------
#define PIN_SPI0_CS    15u // GPIO15
#define PIN_SPI0_MISO  17u // GPIO17
#define PIN_SPI0_MOSI  16u // GPIO16
#define PIN_SPI0_SCK   14u // GPIO14
#define PINS_SPI0_CS   {15u}
#define PINS_SPI0_MISO {17u}
#define PINS_SPI0_MOSI {16u}
#define PINS_SPI0_SCK  {14u}

// Wire Interfaces
// ---------------
#define PIN_WIRE0_SCL_0 12u // GPIO12
#define PIN_WIRE0_SCL_1 20u // GPIO20
#define PIN_WIRE0_SDA   21u // GPIO21
#define PIN_WIRE1_SCL_0 0u  // GPIO0
#define PIN_WIRE1_SCL_1 4u  // GPIO4
#define PIN_WIRE1_SCL_2 14u // GPIO14
#define PIN_WIRE1_SDA_0 1u  // GPIO1
#define PIN_WIRE1_SDA_1 5u  // GPIO5
#define PIN_WIRE1_SDA_2 15u // GPIO15
#define PINS_WIRE0_SCL  {12u, 20u}
#define PINS_WIRE0_SDA  {21u}
#define PINS_WIRE1_SCL  {0u, 4u, 14u}
#define PINS_WIRE1_SDA  {1u, 5u, 15u}

// Serial ports
// ------------
#define PIN_SERIAL0_RX  10u // GPIO10
#define PIN_SERIAL0_TX  11u // GPIO11
#define PIN_SERIAL1_RX  0u  // GPIO0
#define PIN_SERIAL1_TX  1u  // GPIO1
#define PIN_SERIAL2_RX  18u // GPIO18
#define PIN_SERIAL2_TX  19u // GPIO19
#define PINS_SERIAL0_RX {10u}
#define PINS_SERIAL0_TX {11u}
#define PINS_SERIAL1_RX {0u}
#define PINS_SERIAL1_TX {1u}
#define PINS_SERIAL2_RX {18u}
#define PINS_SERIAL2_TX {19u}

// Pin function macros
// -------------------
#define PIN_ADC3  4u  // GPIO4
#define PIN_ADC4  5u  // GPIO5
#define PIN_ADC5  6u  // GPIO6
#define PIN_ADC6  7u  // GPIO7
#define PIN_ADC14 12u // GPIO12
#define PIN_CS    15u // GPIO15
#define PIN_MISO  17u // GPIO17
#define PIN_MOSI  16u // GPIO16
#define PIN_P0    0u  // GPIO0
#define PIN_P1    1u  // GPIO1
#define PIN_P4    4u  // GPIO4
#define PIN_P5    5u  // GPIO5
#define PIN_P6    6u  // GPIO6
#define PIN_P7    7u  // GPIO7
#define PIN_P10   10u // GPIO10
#define PIN_P11   11u // GPIO11
#define PIN_P12   12u // GPIO12
#define PIN_P14   14u // GPIO14
#define PIN_P15   15u // GPIO15
#define PIN_P16   16u // GPIO16
#define PIN_P17   17u // GPIO17
#define PIN_P18   18u // GPIO18
#define PIN_P19   19u // GPIO19
#define PIN_P20   20u // GPIO20
#define PIN_P21   21u // GPIO21
#define PIN_P22   22u // GPIO22
#define PIN_PWM0  6u  // GPIO6
#define PIN_PWM1  7u  // GPIO7
#define PIN_PWM4  18u // GPIO18
#define PIN_PWM5  19u // GPIO19
#define PIN_PWM6  20u // GPIO20
#define PIN_PWM7  21u // GPIO21
#define PIN_PWM8  22u // GPIO22
#define PIN_PWM9  5u  // GPIO5
#define PIN_PWM10 12u // GPIO12
#define PIN_RX0   10u // GPIO10
#define PIN_RX1   0u  // GPIO0
#define PIN_RX2   18u // GPIO18
#define PIN_SCK   14u // GPIO14
#define PIN_SCL1  4u  // GPIO4
#define PIN_SDA0  21u // GPIO21
#define PIN_SDA1  15u // GPIO15
#define PIN_TX0   11u // GPIO11
#define PIN_TX1   1u  // GPIO1
#define PIN_TX2   19u // GPIO19

// Port availability
// -----------------
#define HAS_SERIAL0             1
#define HAS_SERIAL1             1
#define HAS_SERIAL2             1
#define HAS_SPI0                1
#define HAS_WIRE0               1
#define HAS_WIRE1               1
#define SERIAL_INTERFACES_COUNT 3
#define SPI_INTERFACES_COUNT    1
#define WIRE_INTERFACES_COUNT   2

// Arduino pin names
// -----------------
#define PIN_D0  18u // GPIO18
#define PIN_D1  19u // GPIO19
#define PIN_D2  20u // GPIO20
#define PIN_D3  21u // GPIO21
#define PIN_D4  7u  // GPIO7
#define PIN_D5  0u  // GPIO0
#define PIN_D6  1u  // GPIO1
#define PIN_D7  14u // GPIO14
#define PIN_D8  6u  // GPIO6
#define PIN_D9  5u  // GPIO5
#define PIN_D10 4u  // GPIO4
#define PIN_D11 12u // GPIO12
#define PIN_D12 11u // GPIO11
#define PIN_D13 10u // GPIO10
#define PIN_D14 22u // GPIO22
#define PIN_D15 15u // GPIO15
#define PIN_D16 16u // GPIO16
#define PIN_D17 17u // GPIO17
#define PIN_A0  7u  // GPIO7
#define PIN_A1  6u  // GPIO6
#define PIN_A2  5u  // GPIO5
#define PIN_A3  4u  // GPIO4
#define PIN_A4  12u // GPIO12

// Static pin names
// ----------------
static const unsigned char A0 = PIN_A0;
static const unsigned char A1 = PIN_A1;
static const unsigned char A2 = PIN_A2;
static const unsigned char A3 = PIN_A3;
static const unsigned char A4 = PIN_A4;
static const unsigned char D0 = PIN_D0;
static const unsigned char D1 = PIN_D1;
static const unsigned char D2 = PIN_D2;
static const unsigned char D3 = PIN_D3;
static const unsigned char D4 = PIN_D4;
static const unsigned char D5 = PIN_D5;
static const unsigned char D6 = PIN_D6;
static const unsigned char D7 = PIN_D7;
static const unsigned char D8 = PIN_D8;
static const unsigned char D9 = PIN_D9;
static const unsigned char D10 = PIN_D10;
static const unsigned char D11 = PIN_D11;
static const unsigned char D12 = PIN_D12;
static const unsigned char D13 = PIN_D13;
static const unsigned char D14 = PIN_D14;
static const unsigned char D15 = PIN_D15;
static const unsigned char D16 = PIN_D16;
static const unsigned char D17 = PIN_D17;
