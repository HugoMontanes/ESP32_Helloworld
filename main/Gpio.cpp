#include "Gpio.hpp"

void Gpio::gpio_init(const gpio_config_t *config)
{
    inline gpio_config_t config = {
        .pin_bit_mask = (1 << GPIO_NUM_0) | (1 << GPIO_NUM_1),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(config);
}

void Gpio::set_level(gpio_num_t gpio_num, uint32_t level)
{
    gpio_set_level(gpio_num, level);
}