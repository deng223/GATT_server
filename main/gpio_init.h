#ifndef __GPIO_INIT_H__
#define __GPIO_INIT_H__

#include "freertos/FreeRTOS.h"
#include "PinDef.h"
// #include "SpeedProtocol.h"

#define POWEN_ON    gpio_set_level(POWEN,1)
#define POWEN_OFF   gpio_set_level(POWEN,0)
#define LED1_ON    gpio_set_level(LED1, 0)
#define LED1_OFF   gpio_set_level(LED1, 1);
#define LED2_ON    gpio_set_level(LED2, 0)
#define LED2_OFF   gpio_set_level(LED2, 1);
#define BEE_ON  gpio_set_level(BEE, 1);
#define BEE_OFF gpio_set_level(BEE, 0);



void gpio_init(void);
int TouchKey_GetState(void);
void vcc_power_on(void);
void vcc_power_off(void);
void TouchTask(void *pvParameters);
void led_on(void);
void led_off(void);


#endif /*  */