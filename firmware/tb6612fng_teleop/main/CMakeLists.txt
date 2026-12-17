set(controller "../../cupper_motor_controller/main")
idf_component_register(SRCS "main.c" "${controller}/cupper_motor_controller.c"
                       INCLUDE_DIRS "." "${controller}"
                       PRIV_REQUIRES esp_driver_usb_serial_jtag esp_driver_gpio esp_driver_ledc esp_timer)
