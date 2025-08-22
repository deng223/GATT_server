/*
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

/****************************************************************************
*
* This demo showcases BLE GATT server. It can send adv data, be connected by client.
* Run the gatt_client demo, the client demo will automatically connect to the gatt_server demo.
* Client demo will enable gatt_server's notify after connection. The two devices will then exchange
* data.
*
****************************************************************************/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_bt.h"

#include "esp_gap_ble_api.h"
#include "esp_gatts_api.h"
#include "esp_bt_defs.h"
#include "esp_bt_main.h"
#include "esp_gatt_common_api.h"
#include "driver/gpio.h"
#include "sdkconfig.h"

#include "audio_player.h"
#include "gatt.h"
#include "gpio_init.h"

void app_main(void)
{
    gpio_init();
   // 初始化蓝牙
    esp_err_t ret = bluetooth_init();
    if (ret != ESP_OK) {
        ESP_LOGE("MAIN", "Bluetooth initialization failed: %s", esp_err_to_name(ret));
        // 处理初始化失败情况，如重启设备或进入错误处理流程
        return;
    }
    
    ESP_LOGI("MAIN", "Bluetooth initialization successful");
    xTaskCreate(playerInit, "playerInitTask_1", 3072, NULL, 15, NULL);//暂时注释


    // return;
}
