/* This file was auto-generated from hlk-b300.json using boardgen */

#pragma once

// clang-format off

// Pins
// ----
#define PINS_COUNT         13 // Total GPIO count
#define NUM_DIGITAL_PINS   13 // Digital inputs/outputs
#define NUM_ANALOG_INPUTS  7  // ADC inputs
#define NUM_ANALOG_OUTPUTS 8  // PWM & DAC outputs
#define PINS_GPIO_MAX      22 // Last usable GPIO number

// Wire Interfaces
// ---------------
#define PIN_WIRE0_SCL   12u // GPIO12
#define PIN_WIRE0_SDA   13u // GPIO13
#define PIN_WIRE1_SCL_0 0u  // GPIO0
#define PIN_WIRE1_SCL_1 4u  // GPIO4
#define PIN_WIRE1_SDA_0 1u  // GPIO1
#define PIN_WIRE1_SDA_1 5u  // GPIO5
#define PINS_WIRE0_SCL  {12u}
#define PINS_WIRE0_SDA  {13u}
#define PINS_WIRE1_SCL  {0u, 4u}
#define PINS_WIRE1_SDA  {1u, 5u}

// Serial ports
// ------------
#define PIN_SERIAL0_RX  10u // GPIO10
#define PIN_SERIAL0_TX  11u // GPIO11
#define PIN_SERIAL1_RX  1u  // GPIO1
#define PIN_SERIAL1_TX  0u  // GPIO0
#define PINS_SERIAL0_RX {10u}
#define PINS_SERIAL0_TX {11u}
#define PINS_SERIAL1_RX {1u}
#define PINS_SERIAL1_TX {0u}

// Pin function macros
// -------------------
#define PIN_ADC3  4u  // GPIO4
#define PIN_ADC4  5u  // GPIO5
#define PIN_ADC5  6u  // GPIO6
#define PIN_ADC6  7u  // GPIO7
#define PIN_ADC10 8u  // GPIO8
#define PIN_ADC14 12u // GPIO12
#define PIN_ADC15 13u // GPIO13
#define PIN_P0    0u  // GPIO0
#define PIN_P1    1u  // GPIO1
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
#define PIN_P22   22u // GPIO22
#define PIN_PWM0  6u  // GPIO6
#define PIN_PWM1  7u  // GPIO7
#define PIN_PWM2  8u  // GPIO8
#define PIN_PWM3  9u  // GPIO9
#define PIN_PWM8  22u // GPIO22
#define PIN_PWM9  5u  // GPIO5
#define PIN_PWM10 12u // GPIO12
#define PIN_PWM11 13u // GPIO13
#define PIN_RX0   10u // GPIO10
#define PIN_RX1   1u  // GPIO1
#define PIN_SCL0  12u // GPIO12
#define PIN_SDA0  13u // GPIO13
#define PIN_TX0   11u // GPIO11
#define PIN_TX1   0u  // GPIO0

// Port availability
// -----------------
#define HAS_SERIAL0             1
#define HAS_SERIAL1             1
#define HAS_WIRE0               1
#define HAS_WIRE1               1
#define SERIAL_INTERFACES_COUNT 2
#define WIRE_INTERFACES_COUNT   2

// Arduino pin names
// -----------------
#define PIN_D0  7u  // GPIO7
#define PIN_D1  6u  // GPIO6
#define PIN_D2  5u  // GPIO5
#define PIN_D3  4u  // GPIO4
#define PIN_D4  8u  // GPIO8
#define PIN_D5  9u  // GPIO9
#define PIN_D6  12u // GPIO12
#define PIN_D7  13u // GPIO13
#define PIN_D8  22u // GPIO22
#define PIN_D9  10u // GPIO10
#define PIN_D10 11u // GPIO11
#define PIN_D11 1u  // GPIO1
#define PIN_D12 0u  // GPIO0
#define PIN_A0  7u  // GPIO7
#define PIN_A1  6u  // GPIO6
#define PIN_A2  5u  // GPIO5
#define PIN_A3  4u  // GPIO4
#define PIN_A4  8u  // GPIO8
#define PIN_A5  12u // GPIO12
#define PIN_A6  13u // GPIO13

// Static pin names
// ----------------
static const unsigned char A0 = PIN_A0;
static const unsigned char A1 = PIN_A1;
static const unsigned char A2 = PIN_A2;
static const unsigned char A3 = PIN_A3;
static const unsigned char A4 = PIN_A4;
static const unsigned char A5 = PIN_A5;
static const unsigned char A6 = PIN_A6;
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
