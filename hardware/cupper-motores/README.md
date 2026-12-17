# Cupper motor controller · Schematic v1.12

[View the three-page PDF](Cupper.pdf) or open [Cupper.kicad_pro](Cupper.kicad_pro) in KiCad 10 and launch the schematic editor. Keep the sheets, symbol library and symbol table together.

| Sheet | Contents |
| --- | --- |
| [Cupper](Cupper.kicad_sch) | ESP32-S3, two TB6612FNG modules, motor terminals, buzzer and battery sensing |
| [Encoders](Encoders.kicad_sch) | TCA9548A multiplexer and four AS5600 ports |
| [Power](Power.kicad_sch) | Power inputs, polarity protection, 5 V regulator and switched voltage divider |

This revision covers the schematic only. The protection circuits still need component selection and bench testing. Verify module pin assignments before PCB layout.

The U1 symbol uses the pin definitions of [Espressif's ESP32-S3-DevKitC symbol](https://github.com/espressif/kicad-libraries), adapted to show both headers in physical order with the USB ports at the bottom. The local library separates the stacked supply pins and models the 3.3 V output for this design.
