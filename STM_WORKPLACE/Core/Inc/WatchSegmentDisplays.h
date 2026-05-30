
#ifndef __WATCH_SEGMENT_DISPLAYS_H__
#define __WATCH_SEGMENT_DISPLAYS_H__

#include "MC14511.h"

#include "stm32l0xx_hal_tim.h"

typedef struct {
	// ABCD ports and pins.
	GPIO_TypeDef *hoursTensPort;
	uint16_t hoursTensPin;
	GPIO_TypeDef *hoursOnesPort;
	uint16_t hoursOnesPin;
	GPIO_TypeDef *secondsTensPort;
	uint16_t secondsTensPin;
	GPIO_TypeDef *secondsOnesPort;
	uint16_t secondsOnesPin;
	// YEAR ports and pins
	GPIO_TypeDef *yearsThousandsPort;
	uint16_t yearsThousandsPin;
	GPIO_TypeDef *yearsHundredsPort;
	uint16_t yearsHundredsPin;
	GPIO_TypeDef *yearsTensPort;
	uint16_t yearsTensPin;
	GPIO_TypeDef *yearsOnesPort;
	uint16_t yearsOnesPin;
	// MONTHS AND DAYS ports and pins
	GPIO_TypeDef *monthsTensPort;
	uint16_t monthsTensPin;
	GPIO_TypeDef *monthsOnesPort;
	uint16_t monthsOnesPin;
	GPIO_TypeDef *daysTensPort;
	uint16_t daysTensPin;
	GPIO_TypeDef *daysOnesPort;
	uint16_t daysOnesPin;
} WatchSegmentsGpioConfig_t;
/**
 * Initializes the segment displays for the watch. Will display blank characters.
 *
 * @param mc14511_gpio_config The gpio config for the mc14511 chip.
 * @param watch_segment_gpio_config The gpio config for the watch segements
 */
void init_watch_segment_displays(
		MC14511GpioConfig_t *mc14511_gpio_config,
		WatchSegmentsGpioConfig_t *watch_segement_gpio_config);

/**
 * Sets the numbers being displayed onto the watch.
 * @param digits_to_display An array with 4 elements that will be used to display
 * numbers on the watch.
 */
void displayNumbers(SevenSegDisplayOptionsEnum *digits_to_display);

/**
 * Displays the current time onto the seven seg display
 */
void displayTime();
#endif // #define __WATCH_SEGMENT_DISPLAYS_H__
