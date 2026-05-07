// Copyright 2021 Espressif Systems (Shanghai) CO LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License

#include <esp_log.h>
#include <iot_button.h>
#include <button_gpio.h>
#include <driver/gpio.h>
#include <led_driver.h>

#define LED_GPIO_PIN     GPIO_NUM_20
#define LED_POWER_GPIO_PIN GPIO_NUM_19
#define LED_CHANNEL      0 /* RMT_CHANNEL_0 */
#define BUTTON_GPIO_PIN  GPIO_NUM_9

static const char *TAG = "device";
static bool power_gpio_initialized = false;

static void initialize_led_power_gpio(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << LED_POWER_GPIO_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);
    gpio_set_level(LED_POWER_GPIO_PIN, 1);
    ESP_LOGI(TAG, "LED power GPIO%d initialized HIGH", LED_POWER_GPIO_PIN);
}

led_driver_config_t led_driver_get_config()
{
    if (!power_gpio_initialized) {
        initialize_led_power_gpio();
        power_gpio_initialized = true;
    }
    led_driver_config_t config = {
        .gpio = LED_GPIO_PIN,
        .channel = LED_CHANNEL,
    };
    return config;
}

button_gpio_config_t button_driver_get_config()
{
    button_gpio_config_t config = {
        .gpio_num = BUTTON_GPIO_PIN,
        .active_level = 0,
    };
    return config;
}
