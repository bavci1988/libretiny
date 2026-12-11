/* This file was auto-generated from generic-bk7239n.json using boardgen */

#pragma once

// clang-format off

// Pins
// ----
#define PINS_COUNT         24 // Total GPIO count
#define NUM_DIGITAL_PINS   24 // Digital inputs/outputs
#define NUM_ANALOG_INPUTS  9  // ADC inputs
#define NUM_ANALOG_OUTPUTS 12 // PWM & DAC outputs
#define PINS_GPIO_MAX      23 // Last usable GPIO number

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
#define PIN_WIRE0_SDA_0 13u // GPIO13
#define PIN_WIRE0_SDA_1 21u // GPIO21
#define PIN_WIRE1_SCL_0 0u  // GPIO0
#define PIN_WIRE1_SCL_1 4u  // GPIO4
#define PIN_WIRE1_SCL_2 14u // GPIO14
#define PIN_WIRE1_SDA_0 1u  // GPIO1
#define PIN_WIRE1_SDA_1 5u  // GPIO5
#define PIN_WIRE1_SDA_2 15u // GPIO15
#define PINS_WIRE0_SCL  {12u, 20u}
#define PINS_WIRE0_SDA  {13u, 21u}
#define PINS_WIRE1_SCL  {0u, 4u, 14u}
#define PINS_WIRE1_SDA  {1u, 5u, 15u}

// Serial ports
// ------------
#define PIN_SERIAL0_RX  10u // GPIO10
#define PIN_SERIAL0_TX  11u // GPIO11
#define PIN_SERIAL1_RX  1u  // GPIO1
#define PIN_SERIAL1_TX  0u  // GPIO0
#define PIN_SERIAL2_RX  18u // GPIO18
#define PIN_SERIAL2_TX  19u // GPIO19
#define PINS_SERIAL0_RX {10u}
#define PINS_SERIAL0_TX {11u}
#define PINS_SERIAL1_RX {1u}
#define PINS_SERIAL1_TX {0u}
#define PINS_SERIAL2_RX {18u}
#define PINS_SERIAL2_TX {19u}

// Pin function macros
// -------------------
#define PIN_ADC1  2u  // GPIO2
#define PIN_ADC2  3u  // GPIO3
#define PIN_ADC3  4u  // GPIO4
#define PIN_ADC4  5u  // GPIO5
#define PIN_ADC5  6u  // GPIO6
#define PIN_ADC6  7u  // GPIO7
#define PIN_ADC10 8u  // GPIO8
#define PIN_ADC14 12u // GPIO12
#define PIN_ADC15 13u // GPIO13
#define PIN_CS    15u // GPIO15
#define PIN_MISO  17u // GPIO17
#define PIN_MOSI  16u // GPIO16
#define PIN_P0    0u  // GPIO0
#define PIN_P1    1u  // GPIO1
#define PIN_P2    2u  // GPIO2
#define PIN_P3    3u  // GPIO3
#define PIN_P4    4u  // GPIO4
#define PIN_P5    5u  // GPIO5
#define PIN_P6    6u  // GPIO6
#define PIN_P7    7u  // GPIO7
#define PIN_P8    8u  // GPIO8
#define PIN_P9    9u  // GPIO9
#define PIN_P10   10u // GPIO10
#define PIN_P11   11u // GPIO11
#define PIN_P12   12u // GPIO12
#define PIN_P13   13u // GPIO13
#define PIN_P14   14u // GPIO14
#define PIN_P15   15u // GPIO15
#define PIN_P16   16u // GPIO16
#define PIN_P17   17u // GPIO17
#define PIN_P18   18u // GPIO18
#define PIN_P19   19u // GPIO19
#define PIN_P20   20u // GPIO20
#define PIN_P21   21u // GPIO21
#define PIN_P22   22u // GPIO22
#define PIN_P23   23u // GPIO23
#define PIN_PWM0  6u  // GPIO6
#define PIN_PWM1  7u  // GPIO7
#define PIN_PWM2  8u  // GPIO8
#define PIN_PWM3  9u  // GPIO9
#define PIN_PWM4  18u // GPIO18
#define PIN_PWM5  19u // GPIO19
#define PIN_PWM6  20u // GPIO20
#define PIN_PWM7  21u // GPIO21
#define PIN_PWM8  22u // GPIO22
#define PIN_PWM9  5u  // GPIO5
#define PIN_PWM10 12u // GPIO12
#define PIN_PWM11 13u // GPIO13
#define PIN_RX0   10u // GPIO10
#define PIN_RX1   1u  // GPIO1
#define PIN_RX2   18u // GPIO18
#define PIN_SCK   14u // GPIO14
#define PIN_SCL1  14u // GPIO14
#define PIN_SDA1  15u // GPIO15
#define PIN_TX0   11u // GPIO11
#define PIN_TX1   0u  // GPIO0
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
#define PIN_D0  0u  // GPIO0
#define PIN_D1  1u  // GPIO1
#define PIN_D2  2u  // GPIO2
#define PIN_D3  3u  // GPIO3
#define PIN_D4  4u  // GPIO4
#define PIN_D5  5u  // GPIO5
#define PIN_D6  6u  // GPIO6
#define PIN_D7  7u  // GPIO7
#define PIN_D8  8u  // GPIO8
#define PIN_D9  9u  // GPIO9
#define PIN_D10 10u // GPIO10
#define PIN_D11 11u // GPIO11
#define PIN_D12 12u // GPIO12
#define PIN_D13 13u // GPIO13
#define PIN_D14 14u // GPIO14
#define PIN_D15 15u // GPIO15
#define PIN_D16 16u // GPIO16
#define PIN_D17 17u // GPIO17
#define PIN_D18 18u // GPIO18
#define PIN_D19 19u // GPIO19
#define PIN_D20 20u // GPIO20
#define PIN_D21 21u // GPIO21
#define PIN_D22 22u // GPIO22
#define PIN_D23 23u // GPIO23
#define PIN_A0  2u  // GPIO2
#define PIN_A1  3u  // GPIO3
#define PIN_A2  4u  // GPIO4
#define PIN_A3  5u  // GPIO5
#define PIN_A4  6u  // GPIO6
#define PIN_A5  7u  // GPIO7
#define PIN_A6  8u  // GPIO8
#define PIN_A7  12u // GPIO12
#define PIN_A8  13u // GPIO13

// Static pin names
// ----------------
static const unsigned char A0 = PIN_A0;
static const unsigned char A1 = PIN_A1;
static const unsigned char A2 = PIN_A2;
static const unsigned char A3 = PIN_A3;
static const unsigned char A4 = PIN_A4;
static const unsigned char A5 = PIN_A5;
static const unsigned char A6 = PIN_A6;
static const unsigned char A7 = PIN_A7;
static const unsigned char A8 = PIN_A8;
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
static const unsigned char D18 = PIN_D18;
static const unsigned char D19 = PIN_D19;
static const unsigned char D20 = PIN_D20;
static const unsigned char D21 = PIN_D21;
static const unsigned char D22 = PIN_D22;
static const unsigned char D23 = PIN_D23;
