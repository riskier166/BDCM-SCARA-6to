#include "definitions.h"

extern "C" void app_main()
{
    esp_task_wdt_deinit();

    prev = esp_timer_get_time();

    while (1)
    {
        current = esp_timer_get_time();

        if (current - prev >= dt_us)
        {
            prev = current;

            message_length = uart.available();
            if (message_length)
            {
                uart.read(message, message_length);
                message[message_length] = '\r';
                sscanf(message, "%f,%d", &velocity, &dir_stepper);
            }

            int mensaje = sprintf(response, "%.2f,%d\n", velocity, dir_stepper);
            uart2.write(response, mensaje);
        }
    }
}