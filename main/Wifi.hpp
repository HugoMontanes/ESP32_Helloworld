#pragma once

class Wifi
{
public:
    Wifi()
    {
        wifi_enrolee_init();
    };

    ~Wifi() = default;

private:
    void wifi_enrolee_init();
};
