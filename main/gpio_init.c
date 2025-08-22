#include "gpio_init.h"
#include "driver/gpio.h"
/*********************************************************
 * 函数名：gpio_init
 * 函数功能：gpio引脚初始化
 * 形参：无
 * 返回值：无
 * 说明：无
*********************************************************/


void gpio_init(void)
{
    int i = 0;
    int cnt = 0;
    //电源引脚
    gpio_reset_pin(POWEN);
    gpio_set_direction(POWEN, GPIO_MODE_OUTPUT);
    gpio_set_level(POWEN,1);

    //后级电源开关
    gpio_reset_pin(MOD_EN);
    gpio_set_direction(MOD_EN, GPIO_MODE_OUTPUT);
    gpio_set_level(MOD_EN,1);


    //触摸按键引脚
    gpio_reset_pin(TOUCHKEY);
    gpio_set_direction(TOUCHKEY, GPIO_MODE_INPUT);

    //LED灯引脚（ lED1 亮  led2 灭）
    gpio_pad_select_gpio(LED1);
    gpio_set_direction(LED1, GPIO_MODE_OUTPUT);
    gpio_set_level(LED1, 1);
    gpio_pad_select_gpio(LED2);    
    gpio_set_direction(LED2, GPIO_MODE_OUTPUT);    
    gpio_set_level(LED2, 1);

    //蜂鸣器引脚
    gpio_pad_select_gpio(BEE);
    gpio_set_direction(BEE, GPIO_MODE_OUTPUT);
    gpio_set_level(BEE, 0);

    // BEE_ON;
    // vTaskDelay(50/portTICK_PERIOD_MS);
    // BEE_OFF;

    
}

/*********************************************************
 * 函数名:led_on
 * 函数功能:设置LED1灯亮
 * 形参:无
 * 返回值:状态返回
 * 说明:无
*********************************************************/

void led_on(void)
{
    gpio_set_level(LED1,0);
    gpio_set_level(LED2,1);
}


/*********************************************************
 * 函数名:led_off
 * 函数功能:设置LED1灯亮
 * 形参:无
 * 返回值:状态返回
 * 说明:无
*********************************************************/

void led_off(void)
{
    gpio_set_level(LED1,1);
    gpio_set_level(LED2,0);
}

/*********************************************************
 * 函数名:TouchKey_GetState
 * 函数功能:获取触摸按键状态
 * 形参:无
 * 返回值:状态返回
 * 说明:无
*********************************************************/
int TouchKey_GetState(void)
{
    return gpio_get_level(TOUCHKEY);
}

/*********************************************************
 * 函数名:vcc_power_on
 * 函数功能:开启电源
 * 形参:无
 * 返回值:无
 * 说明:无
*********************************************************/
void vcc_power_on(void)
{
    gpio_set_level(POWEN,1);
}

/*********************************************************
 * 函数名:vcc_power_off
 * 函数功能:关闭电源
 * 形参:无
 * 返回值:无
 * 说明:无
*********************************************************/
void vcc_power_off(void)
{
    printf("power off\r\n");
    // powoff_para_storage();
    gpio_set_level(POWEN,0);
}

/*********************************************************
 * 函数名:TouchTask
 * 函数功能:关闭电源
 * 形参:无
 * 返回值:无
 * 说明:无
*********************************************************/
void TouchTask(void *pvParameters)
{
    int cnt = 0;
    int flag = 0;
    while(1)
    {
        if(TouchKey_GetState())
        {
            flag = 1;
            cnt++;
            //printf("cnt:%d\r\n",cnt);
        }
        else{
            flag = 0;
        }
        if(flag == 0 && cnt >=10)
        {
            //printf("vcc_power_off\r\n");
            //vcc_power_off();
        }
        else if(flag == 0 && cnt < 10)
        {
            cnt = 0;
        }
        
        // vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}



















