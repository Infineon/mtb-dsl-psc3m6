################################################################################
# \file defines.mk
#
# \brief
# Defines, needed for the PSOC(TM) Control C3 M6/P6 build recipe.
#
################################################################################
# \copyright
# Copyright (c) 2025-2026, Infineon Technologies AG, or an affiliate of
# Infineon Technologies AG. All rights reserved.
# SPDX-License-Identifier: Apache-2.0
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
################################################################################

ifeq ($(WHICHFILE),true)
$(info Processing $(lastword $(MAKEFILE_LIST)))
endif

include $(MTB_TOOLS__RECIPE_DIR)/make/recipe/defines_common.mk

################################################################################
# General
################################################################################
_MTB_RECIPE__PROGRAM_INTERFACE_SUPPORTED:=KitProg3 JLink

# Compatibility interface for this recipe make
MTB_RECIPE__INTERFACE_VERSION:=2

# Compatible export interfaces
MTB_RECIPE__EXPORT_INTERFACES:=4 5

MTB_RECIPE__NINJA_SUPPORT:=1 2

# The supported toolchains list
ifdef CY_SUPPORTED_TOOLCHAINS
MTB_SUPPORTED_TOOLCHAINS?=$(CY_SUPPORTED_TOOLCHAINS)
else
MTB_SUPPORTED_TOOLCHAINS?=GCC_ARM IAR ARM LLVM_ARM
endif

# For BWC with Makefiles that do anything with CY_SUPPORTED_TOOLCHAINS
CY_SUPPORTED_TOOLCHAINS:=$(MTB_SUPPORTED_TOOLCHAINS)

ifeq ($(MTB_TYPE),PROJECT)
_MTB_RECIPE__IS_MULTI_CORE_APPLICATION:=true
endif

_MTB_RECIPE__ECLIPSE_NEWLINE:=&\#13;&\#10;

#
# Define the default device mode
#
VCORE_ATTRS?=

# Device has internal memory only
ifneq ($(filter SECURE,$(VCORE_ATTRS)),)
_MTB_RECIPE__START_FLASH=0x12000000
else
_MTB_RECIPE__START_FLASH=0x02000000
endif

_MTB_RECIPE__OPENOCD_CHIP_NAME:=psc3
_MTB_RECIPE__OPENOCD_DEVICE_CFG:=infineon/psc3x6.cfg
_MTB_RECIPE__OPENOCD_TARGET_VAR:=psc3
_MTB_RECIPE__JLINK_DEVICE_CFG:=$(shell echo $(DEVICE) | sed 's/^\(.\{12\}\).*/\1/')
_MTB_RECIPE__JLINK_CFG_ATTACH:=$(_MTB_RECIPE__JLINK_DEVICE_CFG)

_MTB_RECIPE__OPENOCD_RUN_RESTART_CMD_ATTACH_ECLIPSE:=flushregs&\#13;&\#10;mon gdb_sync&\#13;&\#10;thread apply all stepi

ifeq (ram,$(APPTYPE))
_MTB_RECIPE__PREBUILT_SECURE_APP:=$(MTB_TOOLS__TARGET_DIR)/TOOLCHAIN_$(TOOLCHAIN)/COMPONENT_PREBUILT_SECURE_APP/secure_region.elf
else
_MTB_RECIPE__PREBUILT_SECURE_APP:=$(MTB_TOOLS__TARGET_DIR)/TOOLCHAIN_$(TOOLCHAIN)/COMPONENT_PREBUILT_SECURE_APP/secure_region_flash.elf
endif
ifeq (,$(_MTB_RECIPE__IS_MULTI_CORE_APPLICATION))
ifneq ($(filter NON_SECURE,$(VCORE_ATTRS)),)
_MTB_RECIPE__ECLIPSE_LAUNCH_APP_COMMANDS:=load $(_MTB_RECIPE__PREBUILT_SECURE_APP)$(_MTB_RECIPE__ECLIPSE_NEWLINE)
endif
endif

################################################################################
# Eclipse IDE overrides for PSC3M6
# Drives the common_export interface_version_4 launch-config templates.
################################################################################

# OpenOCD GDB client: remotetimeout 20 (chip-specific; default is 25)
_MTB_RECIPE__ECLIPSE_OPENOCD_DEBUG_GDB_CLIENT_OTHER_COMMANDS=set mem inaccessible-by-default off$(_MTB_RECIPE__ECLIPSE_NEWLINE)set remotetimeout 20
_MTB_RECIPE__ECLIPSE_OPENOCD_ATTACH_GDB_CLIENT_OTHER_COMMANDS=set mem inaccessible-by-default off$(_MTB_RECIPE__ECLIPSE_NEWLINE)set remotetimeout 20

# OpenOCD Debug run commands — APPTYPE-conditional
# RAM: flushregs, optional secure-app load, then vector-catch + SCB write sequence for RAM execution
# Flash: flushregs, optional secure-app load, then monitor reset init
ifeq (ram,$(APPTYPE))
_MTB_RECIPE__ECLIPSE_OPENOCD_DEBUG_OTHER_RUN_COMMANDS=flushregs$(_MTB_RECIPE__ECLIPSE_NEWLINE)$(_MTB_RECIPE__ECLIPSE_LAUNCH_APP_COMMANDS)mon $(_MTB_RECIPE__OPENOCD_CHIP_NAME).cm33 cortex_m vector_catch reset$(_MTB_RECIPE__ECLIPSE_NEWLINE)set {int}0x52161000=0x34000000$(_MTB_RECIPE__ECLIPSE_NEWLINE)set {int}0x52160004=0x05FA0000$(_MTB_RECIPE__ECLIPSE_NEWLINE)monitor $(_MTB_RECIPE__OPENOCD_CHIP_NAME).cm33 arp_waitstate halted 5000$(_MTB_RECIPE__ECLIPSE_NEWLINE)mon $(_MTB_RECIPE__OPENOCD_CHIP_NAME).cm33 cortex_m vector_catch none
else
_MTB_RECIPE__ECLIPSE_OPENOCD_DEBUG_OTHER_RUN_COMMANDS=flushregs$(_MTB_RECIPE__ECLIPSE_NEWLINE)$(_MTB_RECIPE__ECLIPSE_LAUNCH_APP_COMMANDS)monitor reset init
endif

# OpenOCD Attach POST_TARGET_COMMANDS: drop trailing -c "init"; server is already running
_MTB_RECIPE__ECLIPSE_OPENOCD_ATTACH_POST_TARGET_COMMANDS=-c $(_MTB_RECIPE__ECLIPSE_QUOT)$(_MTB_RECIPE__OPENOCD_CHIP_NAME).$(_MTB_RECIPE__OPENOCD_DEBUG_TARGET_CORE) configure -rtos auto -rtos-wipe-on-reset-halt 1$(_MTB_RECIPE__ECLIPSE_QUOT)$(_MTB_RECIPE__ECLIPSE_NEWLINE)
_MTB_RECIPE__ECLIPSE_OPENOCD_ATTACH_POST_TARGET_COMMANDS+=-c $(_MTB_RECIPE__ECLIPSE_QUOT)gdb_breakpoint_override hard$(_MTB_RECIPE__ECLIPSE_QUOT)

# JLink Debug
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_GDB_PORT_NUMBER:=2334
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_SWO_PORT_NUMBER:=2335
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_TELNET_PORT_NUMBER:=2336
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_FIRST_RESET_SPEED:=1000
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_FIRST_RESET_TYPE:=0
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_SECOND_RESET_TYPE:=0
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_INTERFACE_SPEED:=auto
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_GDB_CLIENT_OTHER_COMMANDS=set mem inaccessible-by-default off$(_MTB_RECIPE__ECLIPSE_NEWLINE)set remotetimeout 20
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_ALLOCATE_SEMIHOSTING_CONSOLE:=false
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_OTHER_RUN_COMMANDS=$(_MTB_RECIPE__ECLIPSE_LAUNCH_APP_COMMANDS)monitor reset
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_LOAD_IMAGE:=true
_MTB_RECIPE__ECLIPSE_JLINK_DEBUG_GDB_SERVER_DEVICE_NAME=$(_MTB_RECIPE__JLINK_DEVICE_CFG)

# JLink Attach
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_GDB_PORT_NUMBER:=2334
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_SWO_PORT_NUMBER:=2335
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_TELNET_PORT_NUMBER:=2336
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_FIRST_RESET_TYPE:=0
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_GDB_CLIENT_OTHER_COMMANDS=set mem inaccessible-by-default off$(_MTB_RECIPE__ECLIPSE_NEWLINE)set remotetimeout 20
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_OTHER_RUN_COMMANDS:=
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_ATTR_BUILD_BEFORE_LAUNCH:=0
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_GDB_SERVER_DEVICE_NAME=$(_MTB_RECIPE__JLINK_CFG_ATTACH)
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_ENABLE_SEMIHOSTING:=true
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_ENABLE_SEMIHOSTING_GDB_CLIENT:=true
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_ENABLE_SEMIHOSTING_TELNET_CLIENT:=true
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_INTERFACE_SPEED:=auto
_MTB_RECIPE__ECLIPSE_JLINK_ATTACH_SECOND_RESET_TYPE:=0