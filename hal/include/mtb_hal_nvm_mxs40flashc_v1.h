/***************************************************************************//**
* File Name: mtb_hal_nvm_mxs40flashc_v1.h
*
* Description:
* Provides a high level interface for interacting with the Infineon embedded
* non-volatile memory (NVM). This is wrapper around the lower level PDL API.
*
********************************************************************************
   * \copyright
* Copyright(c) 2018-2026 Infineon Technologies AG or an affiliate of
* Infineon Technologies AG
*
* SPDX-License-Identifier: Apache-2.0
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*******************************************************************************/

#include "mtb_hal_hw_types.h"
#include "mtb_hal_nvm.h"
#include "cy_utils.h"
#include "mtb_hal_utils_impl.h"
#include <string.h>


#if (MTB_HAL_DRIVER_AVAILABLE_NVM)

#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */


#if defined(COMPONENT_PSC3) || defined(COMPONENT_PSC3M6)
#if defined (COMPONENT_SECURE_DEVICE)
#define CY_FLASH_D_BASE                   CY_DUAL_FLASH_S_SBUS_BASE
#define CY_FLASH_CBUS_D_BASE              CY_DUAL_FLASH_S_CBUS_BASE
#else
#define CY_FLASH_D_BASE                   CY_DUAL_FLASH_NS_SBUS_BASE
#define CY_FLASH_CBUS_D_BASE              CY_DUAL_FLASH_NS_CBUS_BASE
#endif
#endif
/*******************************************************************************
*       Functions
*******************************************************************************/


//--------------------------------------------------------------------------------------------------
// _mtb_hal_flash_convert_status
//--------------------------------------------------------------------------------------------------
__STATIC_INLINE cy_rslt_t _mtb_hal_flash_convert_status(uint32_t pdl_status)
{
    return (pdl_status == CY_FLASH_DRV_OPERATION_STARTED) ? CY_RSLT_SUCCESS : pdl_status;
}


//--------------------------------------------------------------------------------------------------
// _mtb_hal_flash_is_sram_address
//--------------------------------------------------------------------------------------------------
__STATIC_INLINE bool _mtb_hal_flash_is_sram_address(uint32_t address)
{
    #if defined (CY_SRAM0_BASE)
    bool status = ((CY_SRAM0_BASE <= address) && (address < (CY_SRAM0_BASE + CY_SRAM0_SIZE)));
    #if defined (CY_SRAM1_BASE)
    if (!status)
    {
        status =  ((CY_SRAM1_BASE <= address) && (address < (CY_SRAM1_BASE + CY_SRAM1_SIZE)));
    }
    #endif
    return status;
    #else
    return ((CY_SRAM_BASE <= address) && (address < (CY_SRAM_BASE + CY_SRAM_SIZE)));
    #endif
}


//--------------------------------------------------------------------------------------------------
// _mtb_hal_flash_clear_cache
//--------------------------------------------------------------------------------------------------
__STATIC_INLINE void _mtb_hal_flash_clear_cache(bool clearCache)
{
    #if defined (CY_IP_MXS40FLASHC)
    /* PDL automatically clears cache when necessary */
    CY_UNUSED_PARAMETER(clearCache);
    #else
    if (clearCache)
    {
        Cy_SysLib_ClearFlashCacheAndBuffer();
    }
    #endif
    /* This is for cache on CPU SUBSYSTEM. */
    #if defined(CY_FLASH_CBUS_BASE) && defined(CY_IP_M33SYSCPUSS)
    if (clearCache)
    {
        /* TODO: We will replace it once api is provided by PDL(DRIVERS-18245).
           Becasue we read flash memory using CBUS. So we have to invalidate icache after writing
           flash memory */
        ICACHE0->CMD = ICACHE0->CMD | ICACHE_CMD_INV_Msk;
    }
    #endif
}


//--------------------------------------------------------------------------------------------------
// _mtb_hal_flash_run_operation
//--------------------------------------------------------------------------------------------------
__STATIC_INLINE cy_rslt_t _mtb_hal_flash_run_operation(
    _mtb_hal_flash_operation operation, uint32_t address, const uint32_t* data, bool clearCache,
    bool blocking)
{
    cy_rslt_t status = MTB_HAL_NVM_RSLT_ERR_ADDRESS;

    if (_mtb_hal_flash_is_sram_address((uint32_t)data))
    {
        status = (cy_rslt_t)_mtb_hal_flash_convert_status((cy_rslt_t)operation(address, data));
        if (blocking)
        {
            _mtb_hal_flash_clear_cache(clearCache);
        }
    }

    return status;
}


//--------------------------------------------------------------------------------------------------
// _mtb_hal_nvm_is_operation_complete
//--------------------------------------------------------------------------------------------------
__STATIC_INLINE bool _mtb_hal_nvm_is_operation_complete(void)
{
    bool complete = true;

    #if (defined(CY_IP_MXS40SRSS) || (_MTB_HAL_USES_ECT_FLASH) || defined (CY_IP_MXS40FLASHC) || \
    CY_FLASH_NON_BLOCKING_SUPPORTED)
    complete = (CY_FLASH_DRV_SUCCESS == Cy_Flash_IsOperationComplete());
    if (complete)
    {
        _mtb_hal_flash_clear_cache(true);
    }
    #else
    complete = true;
    #endif \
    /* (defined(CY_IP_MXS40SRSS) || (_MTB_HAL_USES_ECT_FLASH) || defined (CY_IP_MXS40FLASHC) ||
       CY_FLASH_NON_BLOCKING_SUPPORTED) */

    return complete;
}


//--------------------------------------------------------------------------------------------------
// _mtb_hal_nvm_read_helper_flash
//--------------------------------------------------------------------------------------------------
__STATIC_INLINE cy_rslt_t _mtb_hal_nvm_read_helper_flash(uint32_t address, uint8_t* data,
                                                         size_t size)
{
    /* If CBUS with icache, we always use CBUS to read flash memory in order to take advantage of
       icache property. */
    #if defined(CY_FLASH_CBUS_BASE) && defined(CY_IP_M33SYSCPUSS) && defined(SBUS_ALIAS_OFFSET)
    memcpy((void*)data, (void*)(address & ~SBUS_ALIAS_OFFSET), size);
    #else
    memcpy((void*)data, (void*)address, size);
    #endif
    return CY_RSLT_SUCCESS;
}


//--------------------------------------------------------------------------------------------------
// _mtb_hal_nvm_erase_helper_flash
//--------------------------------------------------------------------------------------------------
__STATIC_INLINE cy_rslt_t _mtb_hal_nvm_erase_helper_flash(uint32_t address, bool blocking)
{
    #if (defined(CY_IP_MXS40SRSS) || (_MTB_HAL_USES_ECT_FLASH) || defined (CY_IP_MXS40FLASHC))
    cy_rslt_t status;
    uint32_t pdl_status;

    if (blocking)
    {
        pdl_status = Cy_Flash_EraseRow(address);
        _mtb_hal_flash_clear_cache(true);
    }
    else
    {
        pdl_status = Cy_Flash_StartEraseRow(address);
    }
    status = (cy_rslt_t)_mtb_hal_flash_convert_status(pdl_status);
    return status;
    #else // if (defined(CY_IP_MXS40SRSS) || (_MTB_HAL_USES_ECT_FLASH) ||
    // defined(CY_IP_MXS40FLASHC))
    CY_UNUSED_PARAMETER(address);
    CY_UNUSED_PARAMETER(blocking);
    return MTB_HAL_NVM_RSLT_ERR_NOT_SUPPORTED;
    #endif \
    /* if (defined(CY_IP_MXS40SRSS) || (_MTB_HAL_USES_ECT_FLASH) || defined(CY_IP_MXS40FLASHC)) */
}


//--------------------------------------------------------------------------------------------------
// _mtb_hal_nvm_write_helper_flash
//--------------------------------------------------------------------------------------------------
__STATIC_INLINE cy_rslt_t _mtb_hal_nvm_write_helper_flash(uint32_t address, const uint32_t* data,
                                                          bool blocking)
{
    _mtb_hal_flash_operation operation;

    if (blocking)
    {
        operation = Cy_Flash_WriteRow;
    }
    else
    {
        operation = Cy_Flash_StartWrite;
    }

    return _mtb_hal_flash_run_operation(operation, address, data, true, blocking);
}


//--------------------------------------------------------------------------------------------------
// _mtb_hal_nvm_program_helper_flash
//--------------------------------------------------------------------------------------------------
__STATIC_INLINE cy_rslt_t _mtb_hal_nvm_program_helper_flash(uint32_t address, const uint32_t* data,
                                                            bool blocking)
{
    #if (defined(CY_IP_MXS40SRSS) || (_MTB_HAL_USES_ECT_FLASH) || defined (CY_IP_MXS40FLASHC))
    _mtb_hal_flash_operation operation;

    if (blocking)
    {
        operation = Cy_Flash_ProgramRow;
    }
    else
    {
        operation = Cy_Flash_StartProgram;
    }
    return _mtb_hal_flash_run_operation(operation, address, data, true, blocking);
    #else // if (defined(CY_IP_MXS40SRSS) || (_MTB_HAL_USES_ECT_FLASH) ||
    // defined(CY_IP_MXS40FLASHC))
    CY_UNUSED_PARAMETER(address);
    CY_UNUSED_PARAMETER(data);
    CY_UNUSED_PARAMETER(blocking);
    return CY_RSLT_SUCCESS;
    #endif \
    /* if (defined(CY_IP_MXS40SRSS) || (_MTB_HAL_USES_ECT_FLASH) || defined(CY_IP_MXS40FLASHC)) */
}


#if defined(__cplusplus)
}
#endif /* __cplusplus */

#endif /* (MTB_HAL_DRIVER_AVAILABLE_NVM) */
