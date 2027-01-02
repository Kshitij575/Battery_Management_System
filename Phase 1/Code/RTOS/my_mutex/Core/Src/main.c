#include "main.h"
#include "cmsis_os.h"
#include <stdio.h>

ADC_HandleTypeDef hadc2;
UART_HandleTypeDef huart2;

SemaphoreHandle_t xSerialSemaphore;

volatile uint32_t btn_state = 0;
volatile uint32_t sensor_value = 0;

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC2_Init(void);
static void MX_USART2_UART_Init(void);

int uart2_write(int ch);
int __io_putchar(int ch);

void analog_sensor_read(void *pvParameters);
void digital_sensor_read(void *pvParameters);

int main(void)
{
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_ADC2_Init();
  MX_USART2_UART_Init();

  printf("System Initialization...\r\n");

  xSerialSemaphore = xSemaphoreCreateMutex();
  if (xSerialSemaphore == NULL)
  {
    Error_Handler();
  }

  if (xTaskCreate(digital_sensor_read,
                  "ButtonRead",
                  256,
                  NULL,
                  2,
                  NULL) != pdPASS)
  {
    Error_Handler();
  }

  if (xTaskCreate(analog_sensor_read,
                  "SensorRead",
                  256,
                  NULL,
                  1,
                  NULL) != pdPASS)
  {
    Error_Handler();
  }

  vTaskStartScheduler();

  while (1)
  {
  }
}

void digital_sensor_read(void *pvParameters)
{


  while (1)
  {
    GPIO_PinState pin = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
    btn_state = (pin == GPIO_PIN_SET) ? 1U : 0U;

    if (xSemaphoreTake(xSerialSemaphore, pdMS_TO_TICKS(5)) == pdTRUE)
    {
      printf("The button state is : %lu \r\n", (unsigned long)btn_state);
      xSemaphoreGive(xSerialSemaphore);
    }

    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

void analog_sensor_read(void *pvParameters)
{


  while (1)
  {
    if (HAL_ADC_Start(&hadc2) == HAL_OK)
    {
      if (HAL_ADC_PollForConversion(&hadc2, 10) == HAL_OK)
      {
        sensor_value = HAL_ADC_GetValue(&hadc2);
      }
      HAL_ADC_Stop(&hadc2);
    }

    if (xSemaphoreTake(xSerialSemaphore, pdMS_TO_TICKS(5)) == pdTRUE)
    {
      printf("The sensor value : %lu \r\n", (unsigned long)sensor_value);
      xSemaphoreGive(xSerialSemaphore);
    }

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin == GPIO_PIN_0)
  {
    btn_state = (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET) ? 1U : 0U;
  }
}

int uart2_write(int ch)
{
  while (!(USART2->SR & 0x0080))
  {
  }
  USART2->DR = (ch & 0xFF);
  return ch;
}

int __io_putchar(int ch)
{
  uart2_write(ch);
  return ch;
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                              RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_ADC2_Init(void)
{
  ADC_ChannelConfTypeDef sConfig = {0};

  hadc2.Instance = ADC2;
  hadc2.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc2.Init.Resolution = ADC_RESOLUTION_12B;
  hadc2.Init.ScanConvMode = DISABLE;
  hadc2.Init.ContinuousConvMode = DISABLE;
  hadc2.Init.DiscontinuousConvMode = DISABLE;
  hadc2.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc2.Init.NbrOfConversion = 1;
  hadc2.Init.DMAContinuousRequests = DISABLE;
  hadc2.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc2) != HAL_OK)
  {
    Error_Handler();
  }

  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_USART2_UART_Init(void)
{
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();

  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  HAL_NVIC_SetPriority(EXTI0_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif
