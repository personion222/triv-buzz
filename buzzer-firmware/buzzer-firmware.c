#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

const uint BUZZER_PIN = 0;
const uint BUTTON_PIN = 1;

volatile bool button_down = false;

void buzz(uint gpio, uint32_t events);

int main() {
    stdio_init_all();

    gpio_init(BUZZER_PIN);
    gpio_init(BUTTON_PIN);
    
    gpio_set_dir(BUZZER_PIN, GPIO_OUT);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    gpio_set_irq_enabled_with_callback(BUTTON_PIN, GPIO_IRQ_EDGE_FALL, true, &buzz);

    while (true) {
        if (button_down) {
            gpio_put(BUZZER_PIN, 1);
            sleep_ms(250);
            gpio_put(BUZZER_PIN, 0);
            button_down = false;
        }
        tight_loop_contents();
    }
}

void buzz(uint gpio, uint32_t events) {
    button_down = true;
}
