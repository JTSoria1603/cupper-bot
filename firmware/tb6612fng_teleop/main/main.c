#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "driver/usb_serial_jtag.h"
#include "esp_timer.h"
#include "esp_err.h"
#include "cupper_motor_controller.h"
#include "teleop.h"

void app_main(void)
{
    motor_controller_init();
    motor_stop_all();
    usb_serial_jtag_driver_config_t config = USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&config));
    control_t state = CONTROL_INIT;
    for (;;) {
        unsigned char key = 0;
        int count = usb_serial_jtag_read_bytes(&key, 1, pdMS_TO_TICKS(10));
        if (!update(&state, count == 1 ? key : 0, esp_timer_get_time())) {
            continue;
        }
        for (int i = 0; i < MOTOR_COUNT; ++i) {
            motor_set_speed(i, wheel_speed(&state, i));
        }
        char line[80];
        int len = snprintf(line, sizeof(line), "%s Key=%c Speed=%d%% FL/FR/RL/RR=%d %d %d %d\r\n",
                           state.dual ? "2WD" : "4WD", state.motion ? state.motion : '-', state.speed,
                           wheel_speed(&state, 0), wheel_speed(&state, 1),
                           wheel_speed(&state, 2), wheel_speed(&state, 3));
        usb_serial_jtag_write_bytes(line, len, 0);
    }
}
