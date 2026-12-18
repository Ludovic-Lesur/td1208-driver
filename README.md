# Description

This repository contains the **TD1208** Sigfox module driver. For the moment it only implements the basic functions: reset, EP ID reading and uplink communications.

# Dependencies

The driver relies on:

* An external `types.h` header file defining the **standard C types** of the targeted MCU.
* The **embedded utility functions** defined in the [embedded-utils](https://github.com/Ludovic-Lesur/embedded-utils) repository.

Here is the versions compatibility table:

| **td1208-driver** | **embedded-utils** |
|:---:|:---:|
| [sw1.7](https://github.com/Ludovic-Lesur/td1208-driver/releases/tag/sw1.7) | >= [sw7.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw7.0) |
| [sw1.6](https://github.com/Ludovic-Lesur/td1208-driver/releases/tag/sw1.6) | >= [sw7.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw7.0) |
| [sw1.5](https://github.com/Ludovic-Lesur/td1208-driver/releases/tag/sw1.5) | >= [sw7.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw7.0) |
| [sw1.4](https://github.com/Ludovic-Lesur/td1208-driver/releases/tag/sw1.4) | >= [sw7.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw7.0) |
| [sw1.3](https://github.com/Ludovic-Lesur/td1208-driver/releases/tag/sw1.3) | >= [sw7.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw7.0) |
| [sw1.2](https://github.com/Ludovic-Lesur/td1208-driver/releases/tag/sw1.2) | >= [sw7.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw7.0) |
| [sw1.1](https://github.com/Ludovic-Lesur/td1208-driver/releases/tag/sw1.1) | [sw5.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw5.0) to [sw6.2](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw6.2) |
| [sw1.0](https://github.com/Ludovic-Lesur/td1208-driver/releases/tag/sw1.0) | [sw5.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw5.0) to [sw6.2](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw6.2) |

# Compilation flags

| **Flag name** | **Value** | **Description** |
|:---:|:---:|:---:|
| `TD1208_DRIVER_DISABLE_FLAGS_FILE` | `defined` / `undefined` | Disable the `td1208_driver_flags.h` header file inclusion when compilation flags are given in the project settings or by command line. |
| `TD1208_DRIVER_DISABLE` | `defined` / `undefined` | Disable the TD1208 driver. |
| `TD1208_DRIVER_TERMINAL_INSTANCE` | `<value>` | Instance of the terminal used to transmit AT commands. |

# Build

A static library can be compiled by command line with `cmake`.

```bash
mkdir build
cd build
cmake -DCMAKE_TOOLCHAIN_FILE="<toolchain_file_path>" \
      -DTOOLCHAIN_PATH="<arm-none-eabi-gcc_path>" \
      -DTYPES_PATH="<types_file_path>" \
      -DEMBEDDED_UTILS_PATH="<embedded-utils_path>" \
      -DEMBEDDED_UTILS_DELAY_ERROR_BASE_LAST=0 \
      -DEMBEDDED_UTILS_HW_INTERFACE_ERROR_BASE_LAST=0 \
      -DEMBEDDED_UTILS_AT_MASTER_INSTANCES_NUMBER=1 \
      -DEMBEDDED_UTILS_TERMINAL_INSTANCES_NUMBER=1 \
      -DTD1208_DRIVER_TERMINAL_INSTANCE=0 \
      -G "Unix Makefiles" ..
make all
```
