#include "distance_sensor.h"

/* גלובלי (מוגדר פעם אחת כאן) */
volatile float g_distance_cm = 0.0f;

static inline void delay_us(TIM_HandleTypeDef *htim, uint16_t us)
{
  __HAL_TIM_SET_COUNTER(htim, 0);
  while (__HAL_TIM_GET_COUNTER(htim) < us) { }
}

Status_t init_distance_sensor(TIM_HandleTypeDef *timer)
{
  if (HAL_TIM_Base_Start(timer) != HAL_OK)
    return xFAIL;

  HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);
  return xSUCCESS;
}

float read_distance_cm(TIM_HandleTypeDef *t)
{
  /* 1) TRIG pulse 10us */
  HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_SET);
  delay_us(t, TRIG_PULSE_US);
  HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);

  /* 2) wait ECHO rising (timeout 30ms) */
  __HAL_TIM_SET_COUNTER(t, 0);
  while (HAL_GPIO_ReadPin(ECHO_PORT, ECHO_PIN) == GPIO_PIN_RESET)
  {
    if (__HAL_TIM_GET_COUNTER(t) > 30000)  /* 30,000 us */
      return -1.0f;
  }

  /* 3) measure HIGH width (timeout 60ms) */
  __HAL_TIM_SET_COUNTER(t, 0);
  while (HAL_GPIO_ReadPin(ECHO_PORT, ECHO_PIN) == GPIO_PIN_SET)
  {
    if (__HAL_TIM_GET_COUNTER(t) > 60000)
      return -1.0f;
  }

  uint32_t echo_us = __HAL_TIM_GET_COUNTER(t);

  /* distance = (time * speed) / 2 */
  return (echo_us * SPEED_OF_SOUND_CM_PER_US) / 2.0f;
}
