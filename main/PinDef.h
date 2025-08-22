#ifndef __PINDEF_H__
#define __PINDEF_H__

#define SLEEP_ENABLE                 // 低功耗休眠关机使能
#define VOIVE_ENABLE                 // 光栅语音播放使能

#define GPIO_UNUSED 255

#define BATAD       (36)             //电池电量检测
#define TOUCHKEY    (39)             //触摸 按键检测

#define MOD_EN      (33)            //后级电源开关
#define POWEN       (25)             //上电开关，高电平开
#define BEE         (26)              //蜂鸣器控制
#define LED1        (27)             
#define LED2        (14)    
   
/*A组*/
#define VL53A_SCL    (23)              //红外测距
#define VL53A_SDA    (22)              //红外测距
#define VL53A_EN     (5)               //红外测距
#define VL53A_GP1    (GPIO_UNUSED)     //红外测距


/*B组*/
#define VL53B_SCL    (21)              //红外测距
#define VL53B_SDA    (19)              //红外测距
#define VL53B_EN     (18)               //红外测距
#define VL53B_GP1    (GPIO_UNUSED)         //红外测距

#define UART_PORT_NUM        2
#define GPIO_TXD     (17)
#define GPIO_RXD     (16)
#define GPIO_RTS (UART_PIN_NO_CHANGE)
#define GPIO_CTS (UART_PIN_NO_CHANGE)




// #define VL53B_EN     (GPIO_UNUSED)     //红外测距
// #define VL53B_GP1    (17)              //红外测距




// #define VL53A_EN     (5)              //红外测距
// #define VL53A_GP1    (17)              //红外测距
// #define VL53A_SDA    (4)              //红外测距
// #define VL53A_SCL    (16)              //红外测距

// #define VL53B_EN     (22)              //红外测距
// #define VL53B_GP1    (21)              //红外测距
// #define VL53B_SDA    (18)              //红外测距
// #define VL53B_SCL    (19)              //红外测距



#endif /*  */