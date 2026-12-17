# ModusToolbox™ PSC3M6 Device Support Library 1.3.0
## What's Included?

Refer to the [README.md](./README.md) for a complete description of the ModusToolbox™ PSC3M6 Device Support Library.

## Change log
### v1.3.0
* Corrected the Master parameter condition and the DRC parameter ID in the I2C personality. Master functionality is now enabled in Master-Slave mode, so regenerating designs that use this mode changes the generated configuration.
### v1.2.0
* Fixed an issue where MTB generated the incorrect code when HPPASS OpAmp configured to UGB mode
* Fixed an invalid ADC_LOOPBACK_CTRL setting in Cy_HPPASS_DAC_Init when the DAC is configured for ADC loopback mode
* Corrected the HPPASS AREF configuration to ensure  HPPASS_INFRA_AREFV2_AREF_CTRL_VREF_SEL  is set to 1, as required
* TCPWM Group0 CC0 Parallel path visibility is fixed which is based on GRP_DATA_IN_CC0_PRESENT supported by v4.42.0 db
### v1.1.0
* Added support for quadrature decoder
* DRC error for invalid clock configuration for usb
### v1.0.0
* Initial release

## Supported Software and Tools

This version of the ModusToolbox™ PSC3M6 Device Support Library 1.3.0 was validated for the compatibility with the following Software and Tools:

| Software and Tools                                                            | Version      |
| :---                                                                          | :----        |
| ModusToolbox™                                                                 | 3.9          |
| [Infineon Core Library](https://github.com/Infineon/core-lib)                 | 1.8.0        |
| CMSIS                                                                         | 6.1.1        |
| GCC Compiler                                                                  | 14.2.1       |
| IAR Compiler                                                                  | 9.70.4       |
| ARM Compiler 6                                                                | 6.22         |
| FreeRTOS                                                                      | 10.6.203     |


## More information

For more information, refer to the following documents:

* [Infineon Technologies AG](https://www.infineon.com)

---
© Infineon Technologies AG or an affiliate of Infineon Technologies AG, 2026.