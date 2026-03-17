#ifndef INC_TEMPERATURE_SENSOR_H_
#define INC_TEMPERATURE_SENSOR_H_

#include "main.h"

/* Example constants for LM35: 10mV per 1°C */
#define VOLT_SUPPLY_MV        3300.0f
#define ADC_RANGE_COUNTS      4096.0f   /* 12-bit */
#define MILIVOLT_PER_DEGREE   10.0f

extern volatile float g_temperature_c;

Status_t init_temperature_sensor(ADC_HandleTypeDef *adc);
float    read_temperature_c(ADC_HandleTypeDef *adc);

#endif /* INC_TEMPERATURE_SENSOR_H_ */
