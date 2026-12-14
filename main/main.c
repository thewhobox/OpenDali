/*
 * OpenDali firmware - entry point
 *
 * Minimal start: prints chip information and a heartbeat.
 * Target: ESP32-H2 (test module), later ESP32-H21.
 */
#include <stdio.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_log.h"
#include "esp_system.h"

// Thread: uncomment together with REQUIRES openthread in main/CMakeLists.txt
// #include "esp_openthread.h"

static const char *TAG = "opendali";

void app_main(void)
{
    esp_chip_info_t chip_info;
    uint32_t flash_size = 0;

    esp_chip_info(&chip_info);
    esp_flash_get_size(NULL, &flash_size);

    ESP_LOGI(TAG, "OpenDali firmware starting");
    ESP_LOGI(TAG, "Target %s, %d core(s), revision v%d.%d, %" PRIu32 " MB %s flash",
             CONFIG_IDF_TARGET, chip_info.cores,
             chip_info.revision / 100, chip_info.revision % 100,
             flash_size / (1024 * 1024),
             (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? "embedded" : "external");

    // TODO: DALI bus driver (TX/RX via RMT or GPIO + timer)
    // TODO (Thread): esp_openthread_init() / esp_openthread_launch_mainloop()

    uint32_t tick = 0;
    while (true) {
        ESP_LOGI(TAG, "heartbeat %" PRIu32, tick++);
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
