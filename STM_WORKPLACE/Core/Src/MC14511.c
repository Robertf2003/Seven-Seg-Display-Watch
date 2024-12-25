/*
 * MC14511.h
 *
 *  Created on: Dec 22, 2024
 *      Author: myersjrr
 */

#include "MC14511.h"

// HAL libraries
#include "stm32l0xx_hal.h"

void display_char(MC14511GpioConfig_t *mc14511_gpio_config_t,
		SevenSegDisplayOptionsEnum seven_seg_display_option) {
	// Bring all pins to low to make decoding easier(We only turn on a pin if needed, not by each individual digit)
	HAL_GPIO_WritePin(mc14511_gpio_config_t->aPort, mc14511_gpio_config_t->aPin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(mc14511_gpio_config_t->bPort, mc14511_gpio_config_t->bPin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(mc14511_gpio_config_t->cPort, mc14511_gpio_config_t->cPin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(mc14511_gpio_config_t->dPort, mc14511_gpio_config_t->dPin, GPIO_PIN_RESET);

	// The following are setting the bits (msb)A B C D(lsb) on the MC14511 to output
	// the decimal value going into the seven segment display decimal number with its
	// corresponding binary representation. i.e. if 5 then B and D need to be high
	// while A and C are low(0b0101). The MC14511 will turn the segments blank if the
	// binary number is higher than 9.

	// Bit D
	if(seven_seg_display_option == kOne || seven_seg_display_option == kThree ||
			seven_seg_display_option == kFive || seven_seg_display_option == kSeven ||
			seven_seg_display_option == kNine || seven_seg_display_option == kBlank) {
		HAL_GPIO_WritePin(mc14511_gpio_config_t->aPort,
				mc14511_gpio_config_t->aPin, GPIO_PIN_SET);
	}

	// Bit C
	if(seven_seg_display_option == kTwo || seven_seg_display_option == kThree ||
			seven_seg_display_option == kSix || seven_seg_display_option == kSeven ||
			seven_seg_display_option == kBlank) {
		HAL_GPIO_WritePin(mc14511_gpio_config_t->bPort,
				mc14511_gpio_config_t->bPin, GPIO_PIN_SET);
	}

	// Bit B
	if(seven_seg_display_option == kFour || seven_seg_display_option == kFive ||
			seven_seg_display_option == kSix || seven_seg_display_option == kSeven ||
			seven_seg_display_option == kBlank) {
		HAL_GPIO_WritePin(mc14511_gpio_config_t->cPort,
				mc14511_gpio_config_t->cPin, GPIO_PIN_SET);
	}

	// Bit A
	if(seven_seg_display_option == kEight || seven_seg_display_option == kNine ||
			seven_seg_display_option == kBlank) {
		HAL_GPIO_WritePin(mc14511_gpio_config_t->dPort,
				mc14511_gpio_config_t->dPin, GPIO_PIN_SET);
	}

}

