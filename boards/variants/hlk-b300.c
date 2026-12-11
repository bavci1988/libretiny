/* This file was auto-generated from hlk-b300.json using boardgen */

#include <Arduino.h>

#ifdef LT_VARIANT_INCLUDE
#include LT_VARIANT_INCLUDE
#endif

// clang-format off
PinInfo lt_arduino_pin_info_list[PINS_COUNT] = {
	// D0: P5, I2C1_SDA, PWM9, ADC4
	{GPIO5,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C, PIN_NONE, 0},
	// D1: P2, ADC1
	{GPIO2,  PIN_GPIO | PIN_IRQ | PIN_ADC,                     PIN_NONE, 0},
	// D2: P11, SWDIO, UART0_TX
	{GPIO11, PIN_GPIO | PIN_IRQ | PIN_SWD | PIN_UART,          PIN_NONE, 0},
	// D3: P12, I2C0_SCL, PWM10, ADC14
	{GPIO12, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C, PIN_NONE, 0},
	// D4: P14, SCK, I2C1_SCL
	{GPIO14, PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SPI,           PIN_NONE, 0},
	// D5: P17, MISO
	{GPIO17, PIN_GPIO | PIN_IRQ | PIN_SPI,                     PIN_NONE, 0},
	// D6: P20, I2C0_SCL, PWM6
	{GPIO20, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_I2C,           PIN_NONE, 0},
	// D7: P21, I2C0_SDA, PWM7
	{GPIO21, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_I2C,           PIN_NONE, 0},
	// D8: P22, PWM8
	{GPIO22, PIN_GPIO | PIN_IRQ | PIN_PWM,                     PIN_NONE, 0},
	// D9: P0, I2C1_SCL, UART1_TX
	{GPIO0,  PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_UART,          PIN_NONE, 0},
	// D10: P8, PWM2, ADC10
	{GPIO8,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,           PIN_NONE, 0},
	// D11: P1, I2C1_SDA, UART1_RX
	{GPIO1,  PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_UART,          PIN_NONE, 0},
	// D12: P3, ADC2
	{GPIO3,  PIN_GPIO | PIN_IRQ | PIN_ADC,                     PIN_NONE, 0},
	// D13: P4, I2C1_SCL, ADC3
	{GPIO4,  PIN_GPIO | PIN_IRQ | PIN_ADC | PIN_I2C,           PIN_NONE, 0},
};

PinInfo *lt_arduino_pin_gpio_map[] = {
	[0]  = &(lt_arduino_pin_info_list[9]),  // GPIO0 (D9)
	[1]  = &(lt_arduino_pin_info_list[11]), // GPIO1 (D11)
	[2]  = &(lt_arduino_pin_info_list[1]),  // GPIO2 (D1)
	[3]  = &(lt_arduino_pin_info_list[12]), // GPIO3 (D12)
	[4]  = &(lt_arduino_pin_info_list[13]), // GPIO4 (D13)
	[5]  = &(lt_arduino_pin_info_list[0]),  // GPIO5 (D0)
	[8]  = &(lt_arduino_pin_info_list[10]), // GPIO8 (D10)
	[11] = &(lt_arduino_pin_info_list[2]),  // GPIO11 (D2)
	[12] = &(lt_arduino_pin_info_list[3]),  // GPIO12 (D3)
	[14] = &(lt_arduino_pin_info_list[4]),  // GPIO14 (D4)
	[17] = &(lt_arduino_pin_info_list[5]),  // GPIO17 (D5)
	[20] = &(lt_arduino_pin_info_list[6]),  // GPIO20 (D6)
	[21] = &(lt_arduino_pin_info_list[7]),  // GPIO21 (D7)
	[22] = &(lt_arduino_pin_info_list[8]),  // GPIO22 (D8)
};
// clang-format on
