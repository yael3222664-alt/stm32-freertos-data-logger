#ifndef INC_TASKS_H_
#define INC_TASKS_H_

#include "cmsis_os2.h"
#include "main.h"

void tasks_create(TIM_HandleTypeDef *htim, ADC_HandleTypeDef *hadc);

#endif /* INC_TASKS_H_ */
