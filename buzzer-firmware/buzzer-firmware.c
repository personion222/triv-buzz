#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

const uint BUZZER_PIN = 17;
const uint RST_PIN = 16;
volatile bool rst_down = false;

const uint BTN_PINS[] = {3, 2, 1, 0, 4, 5, 6, 7};
const uint LED_PINS[] = {11, 10, 9, 8, 15, 14, 13, 12};
volatile bool btn_down[] = {false, false, false, false, false, false, false, false};

volatile bool buzzed = false;
volatile bool edge_found = false;

void on_btn_press(uint gpio, uint32_t events);

int main() {
    stdio_init_all();

    gpio_init(BUZZER_PIN);
    gpio_init(RST_PIN);
    
    gpio_set_dir(BUZZER_PIN, GPIO_OUT);
    gpio_set_dir(RST_PIN, GPIO_IN);
    gpio_pull_up(RST_PIN);

	for (uint i = 0; i < 8; i++) {
		gpio_init(BTN_PINS[i]);
		gpio_set_dir(BTN_PINS[i], GPIO_IN);
		gpio_pull_up(BTN_PINS[i]);
		gpio_set_irq_enabled_with_callback(BTN_PINS[i], GPIO_IRQ_EDGE_FALL, true, &on_btn_press);

		gpio_init(LED_PINS[i]);
		gpio_set_dir(LED_PINS[i], GPIO_OUT);
		gpio_set_drive_strength(LED_PINS[i], GPIO_DRIVE_STRENGTH_12MA);
	}

    gpio_set_irq_enabled_with_callback(RST_PIN, GPIO_IRQ_EDGE_FALL, true, &on_btn_press);

    while (true) {
		if (!buzzed) {
			edge_found = false;
			for (uint i = 0; i < 8; i++) {
				if (btn_down[i]) {
					edge_found = true;
					printf("edge: %u\n", BTN_PINS[i]);
					btn_down[i] = false;
					sleep_ms(50);
					
				}
			}
			if (edge_found) {
				sleep_ms(25);
				for (uint i = 0; i < 8; i++) {
					if (!gpio_get(BTN_PINS[i])) {
						buzzed = true;
						gpio_put(LED_PINS[i], 1);
						printf("confirmed: %u\n", BTN_PINS[i]);
						gpio_put(BUZZER_PIN, 1);
						sleep_ms(250);
						gpio_put(BUZZER_PIN, 0);
					}
				}
			}
		}
        tight_loop_contents();
    }
}

void on_btn_press(uint gpio, uint32_t events) {
    if (gpio == RST_PIN) {
		for (uint i = 0; i < 8; i++) {
			buzzed = false;
			gpio_put(LED_PINS[i], 0);
		}
	} else {
		for (uint i = 0; i < 8; i++) {
			if (gpio == BTN_PINS[i]) {
				btn_down[i] = true;
			}
		}
	}
}
