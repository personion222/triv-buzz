#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

const uint LED_PINS[] = {11, 10, 9, 8, 15, 14, 13, 12};

int main() {
    stdio_init_all();

	for (uint i = 0; i < 8; i++) {
		gpio_init(LED_PINS[i]);
		gpio_set_dir(LED_PINS[i], GPIO_OUT);
		gpio_set_drive_strength(LED_PINS[i], GPIO_DRIVE_STRENGTH_12MA);
	}

	while (true) {
		for (uint i = 0; i < 8; i++) {
			gpio_put(LED_PINS[i], 1);
			sleep_ms(1000);
			gpio_put(LED_PINS[i], 0);
		}
	}
}
