
#include "MC14511.h"
#include "WatchSegmentDisplays.h"

#include "main.h"
#include "stm32l0xx_hal_tim.h"

#define TIME_DIGIT_LENGTH 4

#define HOURS_TENS_POSITION_INDEX 0
#define HOURS_ONES_POSITION_INDEX 1
#define SECOND_TENS_POSITION_INDEX 2
#define SECOND_ONES_POSITION_INDEX 3

//function prototypes
static void MX_TIM2_Init(void);

extern TIM_HandleTypeDef htim2;

static MC14511GpioConfig_t * m_mc14511_gpio_config;
static WatchSegmentsGpioConfig_t * m_watch_segement_gpio_config;
static SevenSegDisplayOptionsEnum m_digits_to_display[TIME_DIGIT_LENGTH];

void init_watch_segment_displays(MC14511GpioConfig_t *mc14511_gpio_config,
		WatchSegmentsGpioConfig_t *watch_segement_gpio_config) {
	m_mc14511_gpio_config = mc14511_gpio_config;
	m_watch_segement_gpio_config = watch_segement_gpio_config;

	HAL_GPIO_WritePin(m_watch_segement_gpio_config->hoursTensPort,
			m_watch_segement_gpio_config->hoursTensPin,
		  GPIO_PIN_SET);
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->hoursOnesPort,
			m_watch_segement_gpio_config->hoursOnesPin,
		  GPIO_PIN_SET);
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->secondsTensPort,
			m_watch_segement_gpio_config->secondsTensPin,
		  GPIO_PIN_SET);
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->secondsOnesPort,
			m_watch_segement_gpio_config->secondsOnesPin,
		  GPIO_PIN_SET);

	MX_TIM2_Init();
	HAL_TIM_Base_Start_IT(&htim2);
}

void displayNumbers(SevenSegDisplayOptionsEnum *digits_to_display) {
	// Turn off all displays
	for(int i = 0; i < TIME_DIGIT_LENGTH; i++) {
		m_digits_to_display[i] = digits_to_display[i];
	}
}

/**
  * @brief This function handles TIM2 global interrupt.
  */
void TIM2_IRQHandler(void)
{
  static uint32_t index;

  /* USER CODE BEGIN TIM2_IRQn 0 */

  /* USER CODE END TIM2_IRQn 0 */
  HAL_TIM_IRQHandler(&htim2);
  /* USER CODE BEGIN TIM2_IRQn 1 */

  // Turn off the previous segment
  switch(index) {
  	  case HOURS_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->hoursTensPort,
  				  m_watch_segement_gpio_config->hoursTensPin,
				  GPIO_PIN_SET);
  		  break;
  	  case HOURS_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->hoursOnesPort,
  				  m_watch_segement_gpio_config->hoursOnesPin,
				  GPIO_PIN_SET);
  		  break;
  	  case SECOND_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->secondsTensPort,
  				  m_watch_segement_gpio_config->secondsTensPin,
				  GPIO_PIN_SET);
  		  break;
  	  case SECOND_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->secondsOnesPort,
  				  m_watch_segement_gpio_config->secondsOnesPin,
				  GPIO_PIN_SET);
  		  break;
  }
  index = (index + 1) % TIME_DIGIT_LENGTH;
  // turn on the next segment
  switch(index) {
  	  case HOURS_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->hoursTensPort,
  				  m_watch_segement_gpio_config->hoursTensPin,
				  GPIO_PIN_RESET);
  		  break;
  	  case HOURS_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->hoursOnesPort,
  				  m_watch_segement_gpio_config->hoursOnesPin,
				  GPIO_PIN_RESET);
  		  break;
  	  case SECOND_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->secondsTensPort,
  				  m_watch_segement_gpio_config->secondsTensPin,
				  GPIO_PIN_RESET);
  		  break;
  	  case SECOND_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->secondsOnesPort,
  				  m_watch_segement_gpio_config->secondsOnesPin,
				  GPIO_PIN_RESET);
  		  break;
  }
  // Display the character for the current index
  display_char(m_mc14511_gpio_config, m_digits_to_display[index]);
  /* USER CODE END TIM2_IRQn 1 */
}
/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
void MX_TIM2_Init(void)
{
  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  // We want the timer to count down from 5 ms
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 3;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 49999;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_OC_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

