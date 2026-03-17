#include "tasks.h"
#include "distance_sensor.h"
#include "temperature_sensor.h"
#include "led.h"
#include "mutex.h"   /* קיים לשלב הבא (כרגע לא חובה להשתמש) */

typedef struct
{
  TIM_HandleTypeDef *htim;
  ADC_HandleTypeDef *hadc;
} TasksCtx_t;

static TasksCtx_t g_ctx;

/* Task prototypes */
static void TaskMeasureDistance(void *argument);
static void TaskMeasureTemperature(void *argument);
static void TaskAlarm(void *argument);

void tasks_create(TIM_HandleTypeDef *htim, ADC_HandleTypeDef *hadc)
{
  g_ctx.htim = htim;
  g_ctx.hadc = hadc;

  const osThreadAttr_t distAttr = {
    .name = "measureDistance",
    .stack_size = 256 * 4,
    .priority = (osPriority_t)osPriorityNormal
  };

  const osThreadAttr_t tempAttr = {
    .name = "measureTemperature",
    .stack_size = 256 * 4,
    .priority = (osPriority_t)osPriorityNormal
  };

  const osThreadAttr_t alarmAttr = {
    .name = "alarmTask",
    .stack_size = 256 * 4,
    .priority = (osPriority_t)osPriorityAboveNormal
  };

  osThreadNew(TaskMeasureDistance, NULL, &distAttr);
  osThreadNew(TaskMeasureTemperature, NULL, &tempAttr);
  osThreadNew(TaskAlarm, NULL, &alarmAttr);
}

static void TaskMeasureDistance(void *argument)
{
  (void)argument;

  /* אתחול חיישן מרחק (כולל Start לטיימר) */
  init_distance_sensor(g_ctx.htim);

  for (;;)
  {
    float d = read_distance_cm(g_ctx.htim);

    /* בשלב הזה בלי mutex.
       בשלב הבא: lock_dist(); g_distance_cm = d; unlock_dist(); */
    if (d >= 0.0f)
      g_distance_cm = d;

    osDelay(100);
  }
}

static void TaskMeasureTemperature(void *argument)
{
  (void)argument;

  init_temperature_sensor(g_ctx.hadc);

  for (;;)
  {
    float t = read_temperature_c(g_ctx.hadc);

    /* בשלב הזה בלי mutex.
       בשלב הבא: lock_temp(); g_temperature_c = t; unlock_temp(); */
    if (t > -999.0f)
      g_temperature_c = t;

    osDelay(200);
  }
}

static void TaskAlarm(void *argument)
{
  (void)argument;

  led_init();

  uint32_t lastToggle = osKernelGetTickCount();
  uint8_t  ledState = 0;

  for (;;)
  {
    float d = g_distance_cm;
    float t = g_temperature_c;

    if (t > 27.0f && d > 10.0f)
    {
      /* הבהוב */
      uint32_t now = osKernelGetTickCount();
      if ((now - lastToggle) >= 200)
      {
        lastToggle = now;
        ledState ^= 1;
        if (ledState) led_on();
        else          led_off();
      }
    }
    else if (t > 27.0f)
    {
      /* דולק קבוע */
      led_on();
      ledState = 1;
    }
    else
    {
      /* כבוי */
      led_off();
      ledState = 0;
    }

    osDelay(20);
  }
}
