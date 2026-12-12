/* This file was auto-generated from hlk-b300.json using boardgen */

#include <Arduino.h>

#ifdef LT_VARIANT_INCLUDE
#include LT_VARIANT_INCLUDE
#endif

// clang-format off
PinInfo lt_arduino_pin_info_list[PINS_COUNT] = {
	// D0: P5, I2C1_SDA, PWM9, ADC4
	{GPIO5,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D1: P4, I2C1_SCL, ADC3
	{GPIO4,  PIN_GPIO | PIN_IRQ | PIN_ADC | PIN_I2C,            PIN_NONE, 0},
	// D2: P14, SCK, I2C1_SCL
	{GPIO14, PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SPI,            PIN_NONE, 0},
	// D3: P17, MISO
	{GPIO17, PIN_GPIO | PIN_IRQ | PIN_SPI,                      PIN_NONE, 0},
	// D4: P20, I2C0_SCL, PWM6
	{GPIO20, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_I2C,            PIN_NONE, 0},
	// D5: P21, I2C0_SDA, PWM7
	{GPIO21, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_I2C,            PIN_NONE, 0},
	// D6: P22, PWM8
	{GPIO22, PIN_GPIO | PIN_IRQ | PIN_PWM,                      PIN_NONE, 0},
	// D7: P12, I2C0_SCL, PWM10, ADC14
	{GPIO12, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D8: P8, PWM2, ADC10
	{GPIO8,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,            PIN_NONE, 0},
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
	[4]  = &(lt_arduino_pin_info_list[1]),  // GPIO4 (D1)
	[5]  = &(lt_arduino_pin_info_list[0]),  // GPIO5 (D0)
	[8]  = &(lt_arduino_pin_info_list[8]),  // GPIO8 (D8)
	[10] = &(lt_arduino_pin_info_list[9]),  // GPIO10 (D9)
	[11] = &(lt_arduino_pin_info_list[10]), // GPIO11 (D10)
	[12] = &(lt_arduino_pin_info_list[7]),  // GPIO12 (D7)
	[14] = &(lt_arduino_pin_info_list[2]),  // GPIO14 (D2)
	[17] = &(lt_arduino_pin_info_list[3]),  // GPIO17 (D3)
	[20] = &(lt_arduino_pin_info_list[4]),  // GPIO20 (D4)
	[21] = &(lt_arduino_pin_info_list[5]),  // GPIO21 (D5)
	[22] = &(lt_arduino_pin_info_list[6]),  // GPIO22 (D6)
};
// clang-format on
