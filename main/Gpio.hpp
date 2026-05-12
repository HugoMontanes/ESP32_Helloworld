#include <driver/gpio.h>
#include "esp_log.h"
#include "esp_err.h"

class Gpio
{
public:
    Gpio()
    {
        gpio_init(&config);
    };

private:

    void gpio_init(const gpio_config_t *config);

public:

    void set_level(gpio_num_t gpio_num, uint32_t level);

};
