/* This file was auto-generated from hlk-b300.json using boardgen */

#include <Arduino.h>

#ifdef LT_VARIANT_INCLUDE
#include LT_VARIANT_INCLUDE
#endif

// clang-format off
PinInfo lt_arduino_pin_info_list[PINS_COUNT] = {
	// D0: P7, PWM1, ADC6
	{GPIO7,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,            PIN_NONE, 0},
	// D1: P6, PWM0, ADC5
	{GPIO6,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,            PIN_NONE, 0},
	// D2: P5, I2C1_SDA, PWM9, ADC4
	{GPIO5,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D3: P4, I2C1_SCL, ADC3
	{GPIO4,  PIN_GPIO | PIN_IRQ | PIN_ADC | PIN_I2C,            PIN_NONE, 0},
	// D4: P8, PWM2, ADC10
	{GPIO8,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,            PIN_NONE, 0},
	// D5: P9, PWM3
	{GPIO9,  PIN_GPIO | PIN_IRQ | PIN_PWM,                      PIN_NONE, 0},
	// D6: P12, I2C0_SCL, PWM10, ADC14
	{GPIO12, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D7: P13, I2C0_SDA, PWM11, ADC15
	{GPIO13, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D8: P22, PWM8
	{GPIO22, PIN_GPIO | PIN_IRQ | PIN_PWM,                      PIN_NONE, 0},
	// D9: P10, UART0_RX
	{GPIO10, PIN_GPIO | PIN_IRQ | PIN_UART,                     PIN_NONE, 0},
	// D10: P11, UART0_TX
	{GPIO11, PIN_GPIO | PIN_IRQ | PIN_UART,                     PIN_NONE, 0},
	// D11: P1, I2C1_SDA, UART1_RX, SWDIO
	{GPIO1,  PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SWD | PIN_UART, PIN_NONE, 0},
	// D12: P0, I2C1_SCL, UART1_TX, SWCLK
	{GPIO0,  PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SWD | PIN_UART, PIN_NONE, 0},
};

PinInfo *lt_arduino_pin_gpio_map[] = {
	[0]  = &(lt_arduino_pin_info_list[12]), // GPIO0 (D12)
	[1]  = &(lt_arduino_pin_info_list[11]), // GPIO1 (D11)
	[4]  = &(lt_arduino_pin_info_list[3]),  // GPIO4 (D3)
	[5]  = &(lt_arduino_pin_info_list[2]),  // GPIO5 (D2)
	[6]  = &(lt_arduino_pin_info_list[1]),  // GPIO6 (D1)
	[7]  = &(lt_arduino_pin_info_list[0]),  // GPIO7 (D0)
	[8]  = &(lt_arduino_pin_info_list[4]),  // GPIO8 (D4)
	[9]  = &(lt_arduino_pin_info_list[5]),  // GPIO9 (D5)
	[10] = &(lt_arduino_pin_info_list[9]),  // GPIO10 (D9)
	[11] = &(lt_arduino_pin_info_list[10]), // GPIO11 (D10)
	[12] = &(lt_arduino_pin_info_list[6]),  // GPIO12 (D6)
	[13] = &(lt_arduino_pin_info_list[7]),  // GPIO13 (D7)
	[22] = &(lt_arduino_pin_info_list[8]),  // GPIO22 (D8)
};
// clang-format on
