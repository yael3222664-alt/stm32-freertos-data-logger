#ifndef INC_LED_H_
#define INC_LED_H_

#include "main.h"

#define ALARM_LED_PORT  GPIOA
#define ALARM_LED_PIN   GPIO_PIN_10

typedef enum
{
  LED_OFF = 0,
  LED_ON  = 1,
  LED_BLINK = 2
} LedMode_t;

void led_init(void);
void led_on(void);
void led_off(void);

#endif /* INC_LED_H_ */
