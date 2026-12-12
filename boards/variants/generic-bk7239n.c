/* This file was auto-generated from generic-bk7239n.json using boardgen */

#include <Arduino.h>

#ifdef LT_VARIANT_INCLUDE
#include LT_VARIANT_INCLUDE
#endif

// clang-format off
PinInfo lt_arduino_pin_info_list[PINS_COUNT] = {
	// D0: P0, I2C1_SCL, UART1_TX, SWCLK
	{GPIO0,  PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SWD | PIN_UART, PIN_NONE, 0},
	// D1: P1, I2C1_SDA, UART1_RX, SWDIO
	{GPIO1,  PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SWD | PIN_UART, PIN_NONE, 0},
	// D2: P2, ADC1
	{GPIO2,  PIN_GPIO | PIN_IRQ | PIN_ADC,                      PIN_NONE, 0},
	// D3: P3, ADC2
	{GPIO3,  PIN_GPIO | PIN_IRQ | PIN_ADC,                      PIN_NONE, 0},
	// D4: P4, I2C1_SCL, ADC3
	{GPIO4,  PIN_GPIO | PIN_IRQ | PIN_ADC | PIN_I2C,            PIN_NONE, 0},
	// D5: P5, I2C1_SDA, PWM9, ADC4
	{GPIO5,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D6: P6, PWM0, ADC5
	{GPIO6,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,            PIN_NONE, 0},
	// D7: P7, PWM1, ADC6
	{GPIO7,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,            PIN_NONE, 0},
	// D8: P8, PWM2, ADC10
	{GPIO8,  PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC,            PIN_NONE, 0},
	// D9: P9, PWM3
	{GPIO9,  PIN_GPIO | PIN_IRQ | PIN_PWM,                      PIN_NONE, 0},
	// D10: P10, UART0_RX
	{GPIO10, PIN_GPIO | PIN_IRQ | PIN_UART,                     PIN_NONE, 0},
	// D11: P11, UART0_TX
	{GPIO11, PIN_GPIO | PIN_IRQ | PIN_UART,                     PIN_NONE, 0},
	// D12: P12, I2C0_SCL, PWM10, ADC14
	{GPIO12, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D13: P13, I2C0_SDA, PWM11, ADC15
	{GPIO13, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_ADC | PIN_I2C,  PIN_NONE, 0},
	// D14: P14, SCK, I2C1_SCL
	{GPIO14, PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SPI,            PIN_NONE, 0},
	// D15: P15, CS, I2C1_SDA
	{GPIO15, PIN_GPIO | PIN_IRQ | PIN_I2C | PIN_SPI,            PIN_NONE, 0},
	// D16: P16, MOSI
	{GPIO16, PIN_GPIO | PIN_IRQ | PIN_SPI,                      PIN_NONE, 0},
	// D17: P17, MISO
	{GPIO17, PIN_GPIO | PIN_IRQ | PIN_SPI,                      PIN_NONE, 0},
	// D18: P18, PWM4, UART2_RX
	{GPIO18, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_UART,           PIN_NONE, 0},
	// D19: P19, PWM5, UART2_TX
	{GPIO19, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_UART,           PIN_NONE, 0},
	// D20: P20, I2C0_SCL, PWM6
	{GPIO20, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_I2C,            PIN_NONE, 0},
	// D21: P21, I2C0_SDA, PWM7
	{GPIO21, PIN_GPIO | PIN_IRQ | PIN_PWM | PIN_I2C,            PIN_NONE, 0},
	// D22: P22, PWM8
	{GPIO22, PIN_GPIO | PIN_IRQ | PIN_PWM,                      PIN_NONE, 0},
	// D23: P23
	{GPIO23, PIN_GPIO | PIN_IRQ,                                PIN_NONE, 0},
};

PinInfo *lt_arduino_pin_gpio_map[] = {
	[0]  = &(lt_arduino_pin_info_list[0]),  // GPIO0 (D0)
	[1]  = &(lt_arduino_pin_info_list[1]),  // GPIO1 (D1)
	[2]  = &(lt_arduino_pin_info_list[2]),  // GPIO2 (D2)
	[3]  = &(lt_arduino_pin_info_list[3]),  // GPIO3 (D3)
	[4]  = &(lt_arduino_pin_info_list[4]),  // GPIO4 (D4)
	[5]  = &(lt_arduino_pin_info_list[5]),  // GPIO5 (D5)
	[6]  = &(lt_arduino_pin_info_list[6]),  // GPIO6 (D6)
	[7]  = &(lt_arduino_pin_info_list[7]),  // GPIO7 (D7)
	[8]  = &(lt_arduino_pin_info_list[8]),  // GPIO8 (D8)
	[9]  = &(lt_arduino_pin_info_list[9]),  // GPIO9 (D9)
	[10] = &(lt_arduino_pin_info_list[10]), // GPIO10 (D10)
	[11] = &(lt_arduino_pin_info_list[11]), // GPIO11 (D11)
	[12] = &(lt_arduino_pin_info_list[12]), // GPIO12 (D12)
	[13] = &(lt_arduino_pin_info_list[13]), // GPIO13 (D13)
	[14] = &(lt_arduino_pin_info_list[14]), // GPIO14 (D14)
	[15] = &(lt_arduino_pin_info_list[15]), // GPIO15 (D15)
	[16] = &(lt_arduino_pin_info_list[16]), // GPIO16 (D16)
	[17] = &(lt_arduino_pin_info_list[17]), // GPIO17 (D17)
	[18] = &(lt_arduino_pin_info_list[18]), // GPIO18 (D18)
	[19] = &(lt_arduino_pin_info_list[19]), // GPIO19 (D19)
	[20] = &(lt_arduino_pin_info_list[20]), // GPIO20 (D20)
	[21] = &(lt_arduino_pin_info_list[21]), // GPIO21 (D21)
	[22] = &(lt_arduino_pin_info_list[22]), // GPIO22 (D22)
	[23] = &(lt_arduino_pin_info_list[23]), // GPIO23 (D23)
};
// clang-format on
