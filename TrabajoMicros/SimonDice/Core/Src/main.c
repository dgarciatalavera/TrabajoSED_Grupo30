/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define MY_LONG_SEC 6

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

/* USER CODE BEGIN PV */
volatile uint8_t flag=0;
volatile uint8_t num_botones=0;
volatile uint8_t flag_correcto=0;
volatile uint8_t flag_incorrecto=0;
uint8_t secuencia_simon[MY_LONG_SEC];
uint8_t secuencia_jugador[MY_LONG_SEC];
volatile uint8_t timer_flag = 0;
uint16_t time_transcurrido = 0;
uint16_t valor;
ADC_HandleTypeDef hadc1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
/* USER CODE BEGIN PFP */
void Nivel_1_jugar(void);
void Nivel_2_jugar(void);
void Nivel_3_jugar(void);
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);
int Comprobar_entrada_jugador(uint16_t time_limite,uint16_t MY_LONG_SEC);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim2->Instance == TIM2)
    {
        timer_flag = 1;
        time_transcurrido++;
    }
}
/*prueba*/
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	uint32_t tiempo = HAL_GetTick();
	static uint32_t tiempo_ultima_int = 0;
	if (flag == 1) {
		        return;
		    }
	if ((tiempo - tiempo_ultima_int) < 50)
	{
		        return;
}

	if (GPIO_Pin == GPIO_PIN_12) {
		        secuencia_jugador[num_botones] = 0;
		        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
	}
		        else if (GPIO_Pin == GPIO_PIN_13) {
			        secuencia_jugador[num_botones] = 1;
			        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);
		        }
		        else if (GPIO_Pin == GPIO_PIN_14) {
			        secuencia_jugador[num_botones] = 2;
			        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET);}
		        else if (GPIO_Pin == GPIO_PIN_15) {
			        secuencia_jugador[num_botones] = 3;
			        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, GPIO_PIN_SET);}
	num_botones++;
}

int Comprobar_entrada_jugador(uint16_t time_limite,uint16_t MY_LONG_SEC) {
	time_transcurrido=0;
    timer_flag = 0;
    num_botones=0;
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    HAL_TIM_Base_Start_IT(&htim2);

    while (time_transcurrido < time_limite) {
    	if (num_botones >= MY_LONG_SEC) {
    	                HAL_TIM_Base_Stop_IT(&htim2);
    	                return 0;
    	            }
            if (Secuencia_Comprobar()) {
                HAL_TIM_Base_Stop_IT(&htim2);
                return 1;
            }
        }
        HAL_TIM_Base_Stop_IT(&htim2);
        return 0;
}


uint16_t Leer_Valor_CAD(void)
{
    HAL_ADC_Start(&hadc1);
    if(HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY)==HAL_OK)
    {
    valor = HAL_ADC_GetValue(&hadc1);
    }
    HAL_ADC_Stop(&hadc1);
    return valor;
}

uint8_t Elegir_nivel(uint16_t Valor_cad)
{
    uint16_t range = 4095 / 3;
    if (Valor_cad < range) {
        return 1;
    } else if (Valor_cad < range * 2) {
        return 2;
    } else if (Valor_cad < range * 3) {
        return 3;
    }
}

void Generar_secuenciar_y_mostrar_nivel_1(void)
{
    srand(HAL_GetTick());
    for (int j= 0; j < 3; j++) {
        secuencia_simon[j] = rand() % 4;
    }
    flag=1;
        for (int i = 0; i < 3; i++) {
            HAL_GPIO_WritePin(GPIOD, 1 << (secuencia_simon[i] + 12), GPIO_PIN_SET);
            HAL_Delay(1000);
            HAL_GPIO_WritePin(GPIOD, 1 << (secuencia_simon[i] + 12), GPIO_PIN_RESET);
            HAL_Delay(500);
        }
        flag=0;
}

void Generar_secuenciar_y_mostrar_nivel_2(void)
{
    srand(HAL_GetTick());
    for (int j= 0; j < 5; j++) {
        secuencia_simon[j] = rand() % 4;
    }
    flag=1;
        for (int i = 0; i < 5; i++) {
            HAL_GPIO_WritePin(GPIOD, 1 << (secuencia_simon[i] + 12), GPIO_PIN_SET);
            HAL_Delay(700);
            HAL_GPIO_WritePin(GPIOD, 1 << (secuencia_simon[i] + 12), GPIO_PIN_RESET);
            HAL_Delay(400);
        }
        flag=0;
}

void Generar_secuenciar_y_mostrar_nivel_3(void)
{
    srand(HAL_GetTick());
    for (int j= 0; j < 6; j++) {
        secuencia_simon[j] = rand() % 4;
    }
    flag=1;
        for (int i = 0; i < 6; i++) {
            HAL_GPIO_WritePin(GPIOD, 1 << (secuencia_simon[i] + 12), GPIO_PIN_SET);
            HAL_Delay(500);
            HAL_GPIO_WritePin(GPIOD, 1 << (secuencia_simon[i] + 12), GPIO_PIN_RESET);
            HAL_Delay(200);
        }
        flag=0;
}


int Secuencia_Comprobar(void)
{
    for (int i = 0; i < MY_LONG_SEC; i++) {
        if (secuencia_jugador[i] != secuencia_simon[i]) {
            return 0;
        }
    }
    return 1;
}


void Nivel_1_jugar(void) {

	  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_RESET);
	HAL_Delay(600);
    while (1)
    {
    	for (int i = 0; i < 6; i++) {
    	    secuencia_simon[i] = 0;
    	    secuencia_jugador[i]=0;
    	}

    	Generar_secuenciar_y_mostrar_nivel_1();
        if (Comprobar_entrada_jugador(300,4)) {
            if (Secuencia_Comprobar()) {

            	flag_correcto=1;
                for (int i = 0; i < 3; i++) {
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_SET);
                    HAL_Delay(300);
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);
                    HAL_Delay(1500);

                }
            } else {

            	flag_incorrecto=1;
                for (int i = 0; i < 3; i++) {
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_SET);
                    HAL_Delay(200);
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_RESET);
                    HAL_Delay(200);
                }
            }
        }
				else {
				for (int i = 0; i < 3; i++) {
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_SET);
                    HAL_Delay(200);
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_RESET);
                    HAL_Delay(200);
                }
            }
        HAL_Delay(2000);
				break;
    }
}

void Nivel_2_jugar(void) {

	 HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_RESET);
	HAL_Delay(600);
    while (1)
    {
    	for (int i = 0; i < 6; i++) {
    	    secuencia_simon[i] = 0;
    	    secuencia_jugador[i]=0;
    	}

    	Generar_secuenciar_y_mostrar_nivel_2();
        if (Comprobar_entrada_jugador(200,5)) {
            if (Secuencia_Comprobar()) {

            	flag_correcto=1;
                for (int i = 0; i < 3; i++) {
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_SET);
                    HAL_Delay(300);
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);
                    HAL_Delay(1500);

                }
            } else {

            	flag_incorrecto=1;
                for (int i = 0; i < 3; i++) {
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_SET);
                    HAL_Delay(200);
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_RESET);
                    HAL_Delay(200);
                }
            }
        }
				else {
				for (int i = 0; i < 3; i++) {
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_SET);
                    HAL_Delay(200);
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_RESET);
                    HAL_Delay(200);
                }
            }
        HAL_Delay(2000);
				break;
    }
}

void Nivel_3_jugar(void) {

	 HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14, GPIO_PIN_RESET);
	HAL_Delay(600);
    while (1)
    {
    	for (int i = 0; i < 6; i++) {
    	    secuencia_simon[i] = 0;
    	    secuencia_jugador[i]=0;
    	}

    	Generar_secuenciar_y_mostrar_nivel_2();
        if (Comprobar_entrada_jugador(150,7)) {
            if (Secuencia_Comprobar()) {

            	flag_correcto=1;
                for (int i = 0; i < 3; i++) {
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_SET);
                    HAL_Delay(300);
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);
                    HAL_Delay(1500);

                }
            } else {

            	flag_incorrecto=1;
                for (int i = 0; i < 3; i++) {
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_SET);
                    HAL_Delay(200);
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_RESET);
                    HAL_Delay(200);
                }
            }
        }
				else {
				for (int i = 0; i < 3; i++) {
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_SET);
                    HAL_Delay(200);
                    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13, GPIO_PIN_RESET);
                    HAL_Delay(200);
                }
            }
        HAL_Delay(2000);
				break;
    }
}





/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
    uint8_t Nivel_dificultad= 1;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  uint16_t valor_cad= Leer_Valor_CAD();
	  Nivel_dificultad = Elegir_nivel(valor_cad);

	  if (Nivel_dificultad == 1) {
	  	                  Nivel_1_jugar();
	  	              }
	  	  						 else if (Nivel_dificultad == 2) {
	  	  							Nivel_2_jugar();
	  	  						}
	  	  						 else if (Nivel_dificultad == 3) {
	  	  							Nivel_3_jugar();
	  	  						}
	  HAL_Delay(700);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_OFF;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 8;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB12 PB13 PB14 PB15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PD12 PD13 PD14 PD15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
