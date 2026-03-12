#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define BUTTON_GPIO 18
#define LED_GPIO 2

void app_main(void)
{
    gpio_reset_pin(BUTTON_GPIO);
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    gpio_pullup_en(BUTTON_GPIO);

    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    int tempo = 0;

    while (1) {

        if (gpio_get_level(BUTTON_GPIO) == 0) {
            tempo++;

            if (tempo >= 30) {   // ~3 segundos
                printf("EMERGENCIA ACIONADA\n");
                gpio_set_level(LED_GPIO, 1);
            }

        } else {
            tempo = 0;
            gpio_set_level(LED_GPIO, 0);
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}