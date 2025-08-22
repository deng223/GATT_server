// Copyright 2019 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// #include "led_strip.h"
#include "driver/rmt.h"
// #include "speedprotocol.h"

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s.h"
// #include "esp_system.h"
// #include "esp_check.h"
#include "pindef.h"
#include "driver/i2s.h"
#include "esp_log.h"
#include <math.h>
#include <sys/unistd.h>
#include <sys/stat.h>
#include "freertos/queue.h"
#include "esp_heap_caps.h"
#include "driver/uart.h"



/**
 * @brief Initialize the audio and create task to play and control music.
 *        Note: You need to initialize touch before you can initialize audio
 *
 * @param strip LED strip 
 */


//语音指令
#define SHOT                0
#define ON_YOUR_MARKS       1
#define GET_SET             2
#define FALSE_START         3

//播放语言
#define CHINESE             0
#define ENGLISH             1


#define BAUD_RATE 9600	
#define BUF_SIZE (71)

#define SPEEDTRACK_GRATING      1


typedef struct 
{
    #ifdef SPEEDTRACK_GRATING    
    uint8_t     gratingDevstatus;      //光栅板设备状态 0x00:空闲 0x01：开始
    uint16_t    MeasuRange;             //红外测量范围
    uint8_t     DeviceTriFlag;          //设备触发标志 0x00:未触发  0x01：激光A测距触发  0x02:激光B测距触发
    uint16_t    rangingdata;           //测距数据
    uint8_t     SpeedData;              //计算得到的速度
    uint8_t     runninglaps;           //跑步圈数
    uint8_t     gratingdevnum;         //光栅设备数
    uint8_t     gratingVoice;         //光栅语音使能
    #endif 



    uint8_t     voiceDevstatus;     //语音板设备状态
    uint8_t     voicePlayflag;      //播放 0x00:空闲   0x01：各就位  0x02:预备  0x03:枪声 
    uint8_t     voicevolume;        //音量大小   
    uint8_t     voicelanguage;      //0:汉语 1：英语     
    char Wifi_ip[32];    
}SpeedDevConfPara;



/*音频文件从1开始，因此播放时需加一*/
typedef enum {
	VOICE_SHOT 					= 0,			/*开始*/
	VOICE_MARKS 				= 1,			/*各就位*/
	VOICE_READY 				= 2,			/*预备*/
	VOICE_FALSE_START 			= 3,			/*抢跑*/
	VOICE_MARKS_ENGLISH 		= 4,			/*各就位  	英文*/
	VOICE_READY_ENGLISH 		= 5,			/*预备		英文*/
	VOICE_FALSE_START_SENGLISH	= 6,			/*抢跑		英文*/
}VOICE_MP3;

typedef struct 
{
    /* data */
    uint32_t head;     //数组下标，指向队列头布
    uint32_t tail;     //数组下标，指向队列头布 
    uint32_t size;     //队列缓存长度（初始化时赋值）
    uint8_t *buf;      //队列缓存区（初始化时赋值）
}dghQueueType_t;

typedef enum {
    dghQUEUE_OK = 0,   //队列正常 
    dghQUEUE_FULL,     //队列已满 
    dghQUEUE_EMPTY     //队列为空
}dghQueueStatus_t;

dghQueueStatus_t QueueInit(dghQueueType_t *queue,  uint32_t size,uint8_t *buf); //队列初始化
dghQueueStatus_t QueuePush(dghQueueType_t *queue,uint8_t data);     //队列入队
dghQueueStatus_t QueuePop(dghQueueType_t *queue,uint8_t *data);     //队列出队
uint32_t QueuePushArray(dghQueueType_t *queue, uint8_t *data, uint32_t len); //数组入队

void playerInit();
void playMp3(int num);
void  setVolume(uint8_t value100)	;
#ifdef __cplusplus
}
#endif
