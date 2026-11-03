### PSOC™ Control C3 M6/P6 GNU make Build System
This repo provides the build recipe make files and scripts for building and programming PSOC™ Control C3 M6/P6 applications. Builds can be run either through a command-line interface (CLI) or through a supported IDE such as Eclipse or VS Code.

### What's Included?
This release of the PSOC™ Control C3 M6/P6 GNU make build recipe includes complete support for building, programming, and debugging PSOC™ Control C3 M6/P6 application projects. It is expected that a code example contains a top level make file for itself and references a Board Support Package (BSP) that defines specific items, like the PSOC™ Control C3 M6/P6 part, for the target board. Supported functionality includes the following:

* Supported operations:
    * Build
    * Program
    * Debug
    * IDE Integration (Eclipse, VS Code, IAR, uVision)
* Supported toolchains:
    * GCC
    * IAR
    * ARM Compiler 6
    * LLVM Embedded Toolchain for Arm

### What Changed?
#### v1.2.0
* Fixed soft-float configuration for ARM and IAR toolchains. `VFP_SELECT=softfloat` builds no longer select the FPv5-SP hardware FPU.
* Added Advanced Programming Eclipse launch configuration / VS Code task, allowing to launch ModusToolbox™ Programmer over KitProg3 or J-Link.

#### v1.1.0
* Added DWARF debug information for ARM assembler sources (.s and .S) to enable source-level assembly debugging.
* Updated IAR toolchain flags to stop forcing --no_dwarf4 and use the compiler default DWARF format.
* Added support for MTB_PROBE_FREQUENCY_KHZ to configure debug probe clock speed in Eclipse and VS Code launch configs.
* Switched JLink device configuration to use SEGGER JLink aliases.
* Fixed programming image selection to properly support combiner-signer per-project hex images in qprogram_proj flow.
* Fixed VS Code combiner-signer launch config names to allow debug launch config updates from signer configurations.

#### v1.0.0
* Initial release

### Product/Asset Specific Instructions
Builds require that the ModusToolbox tools be installed on your machine. This comes with the ModusToolbox install. On Windows machines, it is recommended that CLI builds be executed using the Cygwin.bat located in ModusToolBox/tools_x.y/modus-shell install directory. This guarantees a consistent shell environment for your builds.

To list the build options, run the "help" target by typing "make help" in CLI. For a verbose documentation on a specific subject type "make help CY_HELP={variable/target}", where "variable" or "target" is one of the listed make variables or targets.

### Supported Software and Tools
This version of the PSOC™ Control C3 M6/P6 build system was validated for compatibility with the following Software and Tools:

| Software and Tools                        | Version |
| :---                                      | :----:  |
| ModusToolbox™ Software Environment        | 3.8     |
| GCC Compiler                              | 14.2.1  |
| LLVM Compiler                             | 22.1.0  |
| IAR Compiler                              | 9.70.2  |
| ARM Compiler                              | 6.22    |

### More information
* [Infineon GitHub](https://github.com/Infineon)
* [ModusToolbox™](https://www.infineon.com/cms/en/design-support/tools/sdk/modustoolbox-software)

---
Copyright (c) 2025-2026, Infineon Technologies AG, or an affiliate of Infineon Technologies AG. All rights reserved.
