#include "esp_log.h"
#include "radar_60g_message.h"

static const char *TAG = "example";

extern "C" void app_main(void)
{
    HeartbeatRadar60GMessage heartbeat;
    uint8_t *frame = heartbeat.createMessageData();

    ESP_LOGI(TAG, "Heartbeat frame length: %d", heartbeat.getLength());

    delete[] frame;
}
