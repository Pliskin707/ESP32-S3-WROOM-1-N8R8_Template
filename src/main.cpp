#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/rmt_tx.h"
#include "esp_log.h"
#include "esp_random.h"

#define TAG "RGB_LED"

// Define WS2812 LED pin
#define LED_PIN GPIO_NUM_38

static rmt_channel_handle_t tx_channel = NULL;
static rmt_encoder_handle_t led_encoder = NULL;

// WS2812 timing at 10MHz (0.1us per tick)
#define T0H 4  // 0.4us
#define T0L 9  // 0.9us
#define T1H 8  // 0.8us
#define T1L 5  // 0.5us
#define RESET 500  // 50us

static void send_ws2812_data(uint8_t r, uint8_t g, uint8_t b) {
    rmt_symbol_word_t symbols[24 + 1];  // 24 bits + reset
    int idx = 0;

    // Send G, R, B
    uint8_t data[3] = {g, r, b};
    for (int byte = 0; byte < 3; byte++) {
        for (int bit = 7; bit >= 0; bit--) {
            if (data[byte] & (1 << bit)) {
                symbols[idx].level0 = 1;
                symbols[idx].duration0 = T1H;
                symbols[idx].level1 = 0;
                symbols[idx].duration1 = T1L;
            } else {
                symbols[idx].level0 = 1;
                symbols[idx].duration0 = T0H;
                symbols[idx].level1 = 0;
                symbols[idx].duration1 = T0L;
            }
            idx++;
        }
    }

    // Reset
    symbols[idx].level0 = 0;
    symbols[idx].duration0 = RESET;
    symbols[idx].level1 = 0;
    symbols[idx].duration1 = 0;

    rmt_transmit_config_t transmit_config = {};
    ESP_ERROR_CHECK(rmt_transmit(tx_channel, led_encoder, symbols, sizeof(symbols), &transmit_config));
    rmt_tx_wait_all_done(tx_channel, portMAX_DELAY);
}

static void led_control_task(void *pvParameters) {
    while (1) {
        // Generate random RGB values
        uint8_t r = esp_random() % 256;
        uint8_t g = esp_random() % 256;
        uint8_t b = esp_random() % 256;

        send_ws2812_data(r, g, b);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

extern "C" void app_main(void)
{
    // Configure RMT TX channel
    rmt_tx_channel_config_t tx_config = {};
    tx_config.gpio_num = LED_PIN;
    tx_config.clk_src = RMT_CLK_SRC_DEFAULT;
    tx_config.resolution_hz = 10 * 1000 * 1000;  // 10MHz
    tx_config.mem_block_symbols = 64;
    tx_config.trans_queue_depth = 1;
    tx_config.flags.invert_out = false;
    tx_config.flags.with_dma = false;
    ESP_ERROR_CHECK(rmt_new_tx_channel(&tx_config, &tx_channel));

    // Simple copy encoder
    rmt_copy_encoder_config_t encoder_config = {};
    ESP_ERROR_CHECK(rmt_new_copy_encoder(&encoder_config, &led_encoder));

    ESP_ERROR_CHECK(rmt_enable(tx_channel));

    ESP_LOGI(TAG, "WS2812 LED initialized");

    // Create the LED control task
    xTaskCreate(led_control_task, "LED Control", 4096, NULL, 5, NULL);
}