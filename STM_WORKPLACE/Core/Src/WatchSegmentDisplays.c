
#include "MC14511.h"
#include "WatchSegmentDisplays.h"

#include "main.h"
#include "stm32l0xx_hal_tim.h"
#include "stm32l0xx_hal_rtc.h"

#define TIME_DIGIT_LENGTH 4
#define YEARS_DIGIT_LENGTH 4
#define DATE_DIGIT_LENGTH 4

#define TOTAL_LENGTH (TIME_DIGIT_LENGTH + YEARS_DIGIT_LENGTH + DATE_DIGIT_LENGTH)

#define HOURS_TENS_POSITION_INDEX 0
#define HOURS_ONES_POSITION_INDEX 1
#define SECOND_TENS_POSITION_INDEX 2
#define SECOND_ONES_POSITION_INDEX 3
#define YEARS_THOUSANDS_POSITION_INDEX 4
#define YEARS_HUNDREDS_POSITION_INDEX 5
#define YEARS_TENS_POSITION_INDEX 6
#define YEARS_ONES_POSITION_INDEX 7
#define MONTHS_TENS_POSITION_INDEX 8
#define MONTHS_ONES_POSITION_INDEX 9
#define DAYS_TENS_POSITION_INDEX 10
#define DAYS_ONES_POSITION_INDEX 11


#define UPPER_BCD_MASK 0xF0
#define LOWER_BCD_MASK 0x0F

#define UPPER_BCD_SHIFT 4

//function prototypes
static void MX_TIM2_Init(void);

extern TIM_HandleTypeDef htim2;

static MC14511GpioConfig_t * m_mc14511_gpio_config;
static WatchSegmentsGpioConfig_t * m_watch_segement_gpio_config;
static SevenSegDisplayOptionsEnum m_digits_to_display[TOTAL_LENGTH];

void init_watch_segment_displays(MC14511GpioConfig_t *mc14511_gpio_config,
		WatchSegmentsGpioConfig_t *watch_segement_gpio_config) {
	m_mc14511_gpio_config = mc14511_gpio_config;
	m_watch_segement_gpio_config = watch_segement_gpio_config;

	// Turn off the TIME segments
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
	// Turn off the YEAR segments
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsThousandsPort,
			m_watch_segement_gpio_config->yearsThousandsPin,
		  GPIO_PIN_SET);
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsHundredsPort,
			m_watch_segement_gpio_config->yearsHundredsPin,
		  GPIO_PIN_SET);
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsTensPort,
			m_watch_segement_gpio_config->yearsTensPin,
		  GPIO_PIN_SET);
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsOnesPort,
			m_watch_segement_gpio_config->yearsOnesPin,
		  GPIO_PIN_SET);
	// Turn off the MONTH and DAY segments
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->monthsTensPort,
			m_watch_segement_gpio_config->monthsTensPin,
		  GPIO_PIN_SET);
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->monthsOnesPort,
			m_watch_segement_gpio_config->monthsOnesPin,
		  GPIO_PIN_SET);
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->daysTensPort,
			m_watch_segement_gpio_config->daysTensPin,
		  GPIO_PIN_SET);
	HAL_GPIO_WritePin(m_watch_segement_gpio_config->daysOnesPort,
			m_watch_segement_gpio_config->daysOnesPin,
		  GPIO_PIN_SET);

	MX_TIM2_Init();
	HAL_TIM_Base_Start_IT(&htim2);
}

void displayNumbers(SevenSegDisplayOptionsEnum *digits_to_display) {
	// Turn off all displays
	for(int i = 0; i < TOTAL_LENGTH; i++) {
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
  	  // YEARS
  	  case YEARS_THOUSANDS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsThousandsPort,
  				  m_watch_segement_gpio_config->yearsThousandsPin,
				  GPIO_PIN_SET);
  		  break;
  	  case YEARS_HUNDREDS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsHundredsPort,
  				  m_watch_segement_gpio_config->yearsHundredsPin,
				  GPIO_PIN_SET);
  		  break;
  	  case YEARS_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsTensPort,
  				  m_watch_segement_gpio_config->yearsTensPin,
				  GPIO_PIN_SET);
  		  break;
  	  case YEARS_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsOnesPort,
  				  m_watch_segement_gpio_config->yearsOnesPin,
				  GPIO_PIN_SET);
  		  break;
  	  // MONTHS AND DATES
  	  case MONTHS_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->monthsTensPort,
  				  m_watch_segement_gpio_config->monthsTensPin,
				  GPIO_PIN_SET);
  		  break;
  	  case MONTHS_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->monthsOnesPort,
  				  m_watch_segement_gpio_config->monthsOnesPin,
				  GPIO_PIN_SET);
  		  break;
  	  case DAYS_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->daysTensPort,
  				  m_watch_segement_gpio_config->daysTensPin,
				  GPIO_PIN_SET);
  		  break;
  	  case DAYS_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->daysOnesPort,
  				  m_watch_segement_gpio_config->daysOnesPin,
				  GPIO_PIN_SET);
  		  break;
  }
  index = (index + 1) % TOTAL_LENGTH;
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
  	  case YEARS_THOUSANDS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsThousandsPort,
  				  m_watch_segement_gpio_config->yearsThousandsPin,
				  GPIO_PIN_RESET);
  		  break;
  	  case YEARS_HUNDREDS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsHundredsPort,
  				  m_watch_segement_gpio_config->yearsHundredsPin,
				  GPIO_PIN_RESET);
  		  break;
  	  case YEARS_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsTensPort,
  				  m_watch_segement_gpio_config->yearsTensPin,
				  GPIO_PIN_RESET);
  		  break;
  	  case YEARS_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->yearsOnesPort,
  				  m_watch_segement_gpio_config->yearsOnesPin,
				  GPIO_PIN_RESET);
  		  break;
  	  // MONTHS AND DATES
  	  case MONTHS_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->monthsTensPort,
  				  m_watch_segement_gpio_config->monthsTensPin,
				  GPIO_PIN_RESET);
  		  break;
  	  case MONTHS_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->monthsOnesPort,
  				  m_watch_segement_gpio_config->monthsOnesPin,
				  GPIO_PIN_RESET);
  		  break;
  	  case DAYS_TENS_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->daysTensPort,
  				  m_watch_segement_gpio_config->daysTensPin,
				  GPIO_PIN_RESET);
  		  break;
  	  case DAYS_ONES_POSITION_INDEX:
  		  HAL_GPIO_WritePin(m_watch_segement_gpio_config->daysOnesPort,
  				  m_watch_segement_gpio_config->daysOnesPin,
				  GPIO_PIN_RESET);
  		  break;
  }
  // Display the character for the current index
  display_char(m_mc14511_gpio_config, m_digits_to_display[index]);
  /* USER CODE END TIM2_IRQn 1 */
}

void displayTime() {
	RTC_TimeTypeDef time = {0};
	RTC_DateTypeDef date = {0};
	SevenSegDisplayOptionsEnum sev_seg_arr[TOTAL_LENGTH];

	HAL_RTC_GetTime(&hrtc, &time, RTC_FORMAT_BCD);
	// Required to read the date after the time call
	HAL_RTC_GetDate(&hrtc, &date, RTC_FORMAT_BCD);

	sev_seg_arr[0] = (time.Hours & UPPER_BCD_MASK) >> UPPER_BCD_SHIFT;
	sev_seg_arr[1] = time.Hours & LOWER_BCD_MASK;

	sev_seg_arr[2] = (time.Minutes & UPPER_BCD_MASK) >> UPPER_BCD_SHIFT;
	sev_seg_arr[3] = time.Minutes & LOWER_BCD_MASK;

	sev_seg_arr[4] = (date.Month & UPPER_BCD_MASK) >> UPPER_BCD_SHIFT;
	sev_seg_arr[5] = date.Month & LOWER_BCD_MASK;

	sev_seg_arr[6] = (date.Date& UPPER_BCD_MASK) >> UPPER_BCD_SHIFT;
	sev_seg_arr[7] = date.Date & LOWER_BCD_MASK;


	sev_seg_arr[8] = 2;
	sev_seg_arr[9] = 0;
	sev_seg_arr[10] = (date.Year & UPPER_BCD_MASK) >> UPPER_BCD_SHIFT;
	sev_seg_arr[11] = date.Year & LOWER_BCD_MASK;
	displayNumbers(sev_seg_arr);
}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 0;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 30000;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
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

}

