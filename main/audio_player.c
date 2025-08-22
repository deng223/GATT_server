/**
  ******************************************************************************
  * @file           : audio_player
  * @version        : v1.0.0-2023.12
  * @brief          : 该文件用于CH7003 语音芯片控制
  ******************************************************************************
  * @attention
  *
  * 适用于 SpeedGrating
  *
  * config.txt说明
  * 使用    0300000
  * 默认波特率 9600
  * 1.触发方式  
  *     0：可打断，播放中再按则从头播放
  *     1.不可打断，播放中再按无效
  *     2：循环播放：按压循环，松开停止
  *     3：循环播放：按压循环，松开播放完停止
  *     4：ON/OSS：按一下播放，再按停止
  *     5：循环播放ALL
  * 2.音量：取值 【00-30】
  * 3.BUSY引脚电平：
  *     1.播放高电平，空闲低电平
  *     0：播放低电平，空闲高电平
  * 4.音频输出模式
  *     1.PWM输出
  *     0.DAC输出
  * 5.检测有效位
  *     1.高电平有效
  *     0.低电平有效
  * 6.低功耗标志
  *     1：进入低功耗
  *     0：不进入低功耗，6mA
  * 
  ******************************************************************************
*/

#include "audio_player.h"

// #include "audio.h"

static const char *TAG = "AUDIO";

uint8_t voiceVolume	=	0x16;		/*音量  模块默认为 30级别*/
uint8_t voiceLanguage;			/*播放语言*/


void playerInit()
{
    vTaskDelay( (1500) / portTICK_PERIOD_MS );          /*语音模块上电初始化完成需要 1 - 1.5s */
 
    uart_config_t uart_config = {
        .baud_rate = BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB,
    };
    int intr_alloc_flags = 1;
#if UART_ISR_IN_IRAM
    intr_alloc_flags = ESP_INTR_FLAG_IRAM;
#endif

    ESP_ERROR_CHECK(uart_driver_install(UART_PORT_NUM, BUF_SIZE * 2, BUF_SIZE * 2, 0, NULL, intr_alloc_flags));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT_NUM, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT_NUM, GPIO_TXD, GPIO_RXD, GPIO_RTS, GPIO_CTS));

    uint8_t *data = (uint8_t *) malloc(BUF_SIZE);
    memset(data,0,BUF_SIZE);
    data[69] = 0x70;
    // vTaskDelay( (1000) / portTICK_PERIOD_MS ); 
    // setVolume(10);
    // vTaskDelay( (1000) / portTICK_PERIOD_MS ); 
    // playMp3(VOICE_MARKS);
   
    while (1) {
        // // Read data from the UART
        // int len = uart_read_bytes(UART_PORT_NUM, data, (BUF_SIZE - 1), 20 / portTICK_RATE_MS);

        // // // Write data back to the UART
        // // uart_write_bytes(UART_PORT_NUM, (const char *) data, len);
        // if (len) {
        //     data[len] = '\0';
        //     // ESP_LOGI(TAG, "Recv str: %s", (char *) data);

        //     printf("\n");
        //     for(int i=0; i<70; i++)
        //     {
        //         printf("rexc : %x ",data[i]);
        //     }
        //     printf("\n");

        //     }
        // int ret = uart_write_bytes(UART_PORT_NUM, (const char *) data, 70);
        // ESP_LOGI("uart","ret : %d",ret);

        //循环播放
        // static int voiceNum = 0;
        // if(voiceNum == 0){   playMp3(VOICE_SHOT);}
        // else{               playMp3(voiceNum 	+ confPara.voicelanguage*3); }
        
        // voiceNum = (voiceNum+1)%4;
        vTaskDelay( (2000) / portTICK_PERIOD_MS );
    }
}

/*
*	@功能：播放指定曲目
*	@参数：
		无
*	@返回值: 无
*	@说明：音频文件从1开始，因此播放时内部加一
*/
void playMp3(int num)
{
    // if(!confPara.gratingVoice)              //光栅语音标志位为否，直接返回不播放f
    // {
    //     return;
    // }
	uint8_t data[7];
	data[0] = 0x7E;
	data[1] = 0x13;			//播放指令
	data[2] = 0x00;			// 数据长 高位
	data[3] = 0x02;			// 数据长 低位
	data[4] = 0x00;			// 语音段 高位
	data[5] = num+1;			// 语音段 地位
	data[6] = 0xEF;			
	
	
    /*串口发送*/
    int ret = uart_write_bytes(UART_PORT_NUM, (const char *) data, 7);
     // 打印发送的数据
    printf("发送MP3播放指令: ");
    for(int i = 0; i < 7; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
    ESP_LOGI(TAG,"dgh_uart ret : %d",ret);

}


/* 设置音量大小 */
void  setVolume(uint8_t value100)	
{
	//设置音量为百分比制，但CH7003音量只有30级,在此转换
	uint8_t value = (float)((int)value100*48)/100;
	
	
	uint8_t data[7];
	data[0] = 0x7E;
	data[1] = 0x16;			// 音量指令
	data[2] = 0x00;			// 数据长 高位
	data[3] = 0x02;			// 数据长 低位
	data[4] = 0x01;			// 音量 高位	【00 关机不保存  01 关机保存】	
	data[5] = value;		// 音量 地位	音量：0-30级(0x00-0x1E)
    // data[5] = 0x10;		// 音量 地位	音量：0-30级(0x00-0x1E)
	data[6] = 0xEF;		

    /*串口发送*/
    int ret = uart_write_bytes(UART_PORT_NUM, (const char *) data, 7);
    for(int i = 0; i < 7; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
    ESP_LOGI(TAG,"uart ret : %d",ret);
}

/**
****************************************************************
* @brief   初始化创建队列，每个队列必须执行该函数才能使用
* @param   queue, 队列变量指针
* @param   buffer, 队列缓冲区指针
* @param   size,队列缓冲区长度
* @return  初始化队列是否成功
****************************************************************
*/

dghQueueStatus_t QueueInit(dghQueueType_t *queue,  uint32_t size,uint8_t *buf)
{
    queue ->head = 0;
    queue ->tail = 0;
    queue ->size = size;
    queue ->buf =buf;

    return dghQUEUE_OK;

}

/**
****************************************************************
* @brief   从队列中弹出数据
* @param   queue, 队列变量指针
* @param   buffer, 待弹出的数据缓存地址
* @return 弹出队列是否成功
****************************************************************
*/
dghQueueStatus_t QueuePop(dghQueueType_t *queue, uint8_t *data)
{
    if(queue->head == queue->tail)
    {
        return dghQUEUE_EMPTY;
    }
    *data = queue->buf[queue->head];
    queue->head = (queue->head + 1) % queue->size;
    return dghQUEUE_OK;
}


/**
****************************************************************
* @brief   压入数据到队列中
* @param   queue, 队列变量指针
* @param   buffer, 待压入的数据
* @return 压入数据是否成功
****************************************************************
*/
dghQueueStatus_t QueuePush(dghQueueType_t *queue, uint8_t data)
{
    uint32_t index = (queue->tail +1) % queue->size;
    if(index ==queue->head)
    {
        return dghQUEUE_FULL;
    }
    
    queue->buf[queue->tail] = data;
    queue->tail = index;
    return dghQUEUE_OK;
}
/**
****************************************************************
* @brief   压入一组数据到队列中
* @param   queue, 队列变量指针
* @param   buffer, 待压入的数据
* @param   len, 待压入的数据的个数
* @return 压入的实际数据个数
****************************************************************
*/
uint32_t QueuePushArray(dghQueueType_t *queue, uint8_t *data, uint32_t len)
{
    uint32_t i;
    for(i=0;i<len;i++)
    {
        if(QueuePop(queue,data[i]) != dghQUEUE_OK)
        {
            break;
        }
    }
    return i;
}