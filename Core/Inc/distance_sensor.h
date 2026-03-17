#ifndef INC_DISTANCE_SENSOR_H_
#define INC_DISTANCE_SENSOR_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32l1xx_hal.h"
#include "main.h"

#define TRIG_PIN   GPIO_PIN_8
#define TRIG_PORT  GPIOA

#define ECHO_PIN   GPIO_PIN_9
#define ECHO_PORT  GPIOA

#define TRIG_PULSE_US               10u
#define SPEED_OF_SOUND_CM_PER_US    0.0343f

extern volatile float g_distance_cm;

Status_t init_distance_sensor(TIM_HandleTypeDef *timer);
float    read_distance_cm(TIM_HandleTypeDef *sensorTimer);

#ifdef __cplusplus
}
#endif

#endif
