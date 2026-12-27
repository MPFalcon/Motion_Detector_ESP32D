
#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/gpio.h"

#include "common.h"
#include "net.h"

#define INPUT_MASK (1u << GPIO_NUM_13)

const char * TAG = "motion_sensor";

TaskHandle_t xHandlerDetect;
TaskHandle_t xHandlerResponse;

static uint8_t init_inputs(gpio_config_t * io_conf)
{
    uint8_t status_code = FAILURE;

    if (NULL == io_conf)
    {
        DEBUGPRINTF("%s", "NULL POINTER DETECTED");
        goto EXIT;
    }

    // interrupt of rising edge
    io_conf->intr_type = GPIO_INTR_POSEDGE;
    // bit mask of the pins, use GPIO 25 here
    io_conf->pin_bit_mask = INPUT_MASK;
    // set as input mode
    io_conf->mode = GPIO_MODE_INPUT;
    // enable pull-up mode
    io_conf->pull_up_en = GPIO_PULLUP_ENABLE;
    if (ESP_OK != gpio_config(io_conf))
    {
        ERRORPRINTF(gpio_config());
        goto EXIT;
    }

    status_code = SUCCESS;
EXIT:
    return status_code;
}

static void detection_triggered(void * pvParameters)
{
    uint8_t          detected  = 1;
    volatile uint8_t triggered = 0;

    DEBUGPRINTF("Detecting...");
    for (;;)
    {
        if (detected == gpio_get_level(GPIO_NUM_13))
        {
            triggered = 1;
            DEBUGPRINTF("%s", "Human Detected!");
            xTaskNotifyGive(xHandlerResponse);
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

static void detection_response(void * pvParameters)
{
    // const TickType_t xMaxExpectedBlockTime = pdMS_TO_TICKS(2000);
    char * pcTaskName;

    pcTaskName = (char *)pvParameters;

    for (;;)
    {
        DEBUGPRINTF("Waiting to respond...");
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        DEBUGPRINTF("Notification Received!!  Processing...");
        if (SUCCESS != send_notification(MOTION_DETECTED, 1))
        {
            ERRORPRINTF("Failed to send notification");
        }
        vTaskDelay(pdMS_TO_TICKS(15000));
        xTaskNotifyGive(xHandlerDetect);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void app_main(void)
{
    uint8_t       status_code = FAILURE;
    gpio_config_t in_io_conf  = { 0 };

    if (SUCCESS != init_inputs(&in_io_conf))
    {
        ERRORPRINTF(init_inputs());
        goto EXIT;
    }

    if (SUCCESS != net_init())
    {
        ERRORPRINTF(net_init());
        goto EXIT;
    }

    /* Create Task */
    xTaskCreate(detection_response,
                "detection_response",
                2048,
                NULL,
                1u,
                &xHandlerResponse);
    xTaskCreate(detection_triggered,
                "detection_triggered",
                2048,
                NULL,
                1u,
                &xHandlerDetect);

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(10));
    }

EXIT:
    if (SUCCESS == status_code)
    {
        printf("\nFirmware halted successfully...\n");
    }
    else
    {
        printf("\nFirmware halted with errors...\n");
    }
}

// EOF
