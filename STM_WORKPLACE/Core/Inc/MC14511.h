/*
 * MC14511.h
 *
 * Driver file for the MC14511 chip. This is used to make displaying digits a little easier
 * using this driver. Right now all function work with the precondition that the following pins
 * are wired LE(0) BI(1) LT(1). For more information please read the MC14511 datasheet
 *  Created on: Dec 22, 2024
 *      Author: myersjrr
 */


#ifndef __MC14511_H__
#define __MC14511_H__

#include "stm32l0xx_hal.h"

/**
 * A struct that contains the gpio information for each input pin of the
 * MC14511. This includes details such as the pin itself and its port.
 */
typedef struct {
	// ABCD ports and pins.
	GPIO_TypeDef *aPort;
	uint16_t aPin;
	GPIO_TypeDef *bPort;
	uint16_t bPin;
	GPIO_TypeDef *cPort;
	uint16_t cPin;
	GPIO_TypeDef *dPort;
	uint16_t dPin;
} MC14511GpioConfig_t;

// The options that can be displayed on the seven segment display.
typedef enum {
	kZero,
	kOne,
	kTwo,
	kThree,
	kFour,
	kFive,
	kSix,
	kSeven,
	kEight,
	kNine,
	kBlank,
} SevenSegDisplayOptionsEnum;

/**
 * Displays a character out of the MC14511 given a seven_seg_display_option.
 * @param The gpio struct that provides information about the input pins
 * to the MC14511
 * @param seven_seg_display_option The character being displayed
 */
void display_char(MC14511GpioConfig_t *mc14511_gpio_config_t, SevenSegDisplayOptionsEnum seven_seg_display_option);
#endif

