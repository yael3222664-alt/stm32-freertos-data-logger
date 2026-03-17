#include "temperature_sensor.h"

volatile float g_temperature_c = 0.0f;

Status_t init_temperature_sensor(ADC_HandleTypeDef *adc)
{

  (void)adc;
  return xSUCCESS;
}

float read_temperature_c(ADC_HandleTypeDef *adc)
{
  if (HAL_ADC_Start(adc) != HAL_OK)
    return -1000.0f;

  if (HAL_ADC_PollForConversion(adc, 10) != HAL_OK)
  {
    HAL_ADC_Stop(adc);
    return -1000.0f;
  }

  uint16_t adc_value = (uint16_t)HAL_ADC_GetValue(adc);
  HAL_ADC_Stop(adc);

  float mv = adc_value * (VOLT_SUPPLY_MV / ADC_RANGE_COUNTS);
  float tempC = mv / MILIVOLT_PER_DEGREE;
  return tempC;
}
