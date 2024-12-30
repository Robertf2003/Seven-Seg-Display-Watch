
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
#endif // #define __WATCH_SEGMENT_DISPLAYS_H__
