/* This file was auto-generated from t7-2s.json using boardgen */

#include <Arduino.h>

#ifdef LT_VARIANT_INCLUDE
#include LT_VARIANT_INCLUDE
#endif

// clang-format off
PinInfo lt_arduino_pin_info_list[PINS_COUNT] = {
	// D0: P4, I2C1_SCL, ADC3
	{GPIO4,  PIN_GPIO | PIN_IRQ | PIN_ADC | PIN_I2C,            PIN_NONE, 0},
	// D1: P5, I2C1_SDA, PWM9, ADC4
	{GPIO5,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D2: P10, UART0_RX
	{GPIO10, PIN_GPIO | PIN_IRQ | PIN_UART,                     PIN_NONE, 0},
	// D3: P6, PWM0, ADC5
	{GPIO6,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,            PIN_NONE, 0},
	// D4: P11, UART0_TX
	{GPIO11, PIN_GPIO | PIN_IRQ | PIN_UART,                     PIN_NONE, 0},
	// D5: P7, PWM1, ADC6
	{GPIO7,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,            PIN_NONE, 0},
	// D6: P12, I2C0_SCL, PWM10, ADC14
	{GPIO12, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D7: P14, SCK, I2C1_SCL
	{GPIO14, PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SPI,            PIN_NONE, 0},
	// D8: P0, I2C1_SCL, UART1_RX, SWCLK
	{GPIO0,  PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SWD | PIN_UART, PIN_NONE, 0},
	// D9: P1, I2C1_SDA, UART1_TX, SWDIO
	{GPIO1,  PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SWD | PIN_UART, PIN_NONE, 0},
};

PinInfo *lt_arduino_pin_gpio_map[] = {
	[0]  = &(lt_arduino_pin_info_list[8]), // GPIO0 (D8)
	[1]  = &(lt_arduino_pin_info_list[9]), // GPIO1 (D9)
	[4]  = &(lt_arduino_pin_info_list[0]), // GPIO4 (D0)
	[5]  = &(lt_arduino_pin_info_list[1]), // GPIO5 (D1)
	[6]  = &(lt_arduino_pin_info_list[3]), // GPIO6 (D3)
	[7]  = &(lt_arduino_pin_info_list[5]), // GPIO7 (D5)
	[10] = &(lt_arduino_pin_info_list[2]), // GPIO10 (D2)
	[11] = &(lt_arduino_pin_info_list[4]), // GPIO11 (D4)
	[12] = &(lt_arduino_pin_info_list[6]), // GPIO12 (D6)
	[14] = &(lt_arduino_pin_info_list[7]), // GPIO14 (D7)
};
// clang-format on
