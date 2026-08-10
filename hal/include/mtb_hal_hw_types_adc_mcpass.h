/***************************************************************************//**
* \file mtb_hal_hw_types_adc_mcpass.h
*
*********************************************************************************
* \copyright
* Copyright(c) 2024-2026 Infineon Technologies AG or an affiliate of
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

#pragma once

#include "cy_pdl.h"
#include "mtb_hal_hw_types_clock.h"

#if defined(CY_IP_MXS40MCPASS)
 /**
 * \ingroup group_hal_availability
 * \{
 */

#if !defined(MTB_HAL_DRIVER_AVAILABLE_ADC)
/** Macro specifying whether the ADC driver is available for the current device */
#define MTB_HAL_DRIVER_AVAILABLE_ADC (1u)
#endif // !defined(MTB_HAL_DRIVER_AVAILABLE_ADC)

/** \} group_hal_availability */

#if !defined(_MTB_HAL_DRIVER_AVAILABLE_ADC_SAR)
#define _MTB_HAL_DRIVER_AVAILABLE_ADC_SAR (1u)
#endif // !defined(_MTB_HAL_DRIVER_AVAILABLE_ADC_SAR)


/* Use the full PDL channel count so all result positions (12 direct + up to 24 muxed on v3)
 * are accessible. CY_HPPASS_SAR_CHAN_NUM is 28 for v1 and 36 for v3. */
#define CY_SAR_MAX_NUM_CHANNELS CY_HPPASS_SAR_CHAN_NUM

struct _mtb_hal_adc_channel_s;

/**
 * @brief ADC object
 *
 * Application code should not rely on the specific contents of this struct.
 * They are considered an implementation detail which is subject to change
 * between platforms and/or HAL releases.
 */
typedef struct
{
    struct _mtb_hal_adc_channel_s*      channel_config[CY_SAR_MAX_NUM_CHANNELS]; //!< Channel
                                                                                 //!< configs
    HPPASS_Type*                        base; //!< HPPASS base pointer
    uint32_t                            enabled_channels;   //!< Enabled channel mask (ch 0-31)
    uint32_t                            enabled_channels_2; //!< Enabled channel mask (ch 32-35)
    uint32_t                            enabled_groups; //!< Enabled group mask
    uint32_t                            enabled_triggers; //!< Enabled trigger mask
    uint32_t                            enabled_diff;   //!< Differential channel mask (ch 0-31)
    uint32_t                            enabled_diff_2; //!< Differential channel mask (ch 32-35)
    uint32_t                            enabled_average;   //!< Averaging channel mask (ch 0-31)
    uint32_t                            enabled_average_2; //!< Averaging channel mask (ch 32-35)
    const mtb_hal_clock_t*              clock; //!< Clock resource
    bool                                continuous_scanning; //!< Continuous scan mode
} mtb_hal_adc_t;

/**
 * @brief ADC configurator struct
 *
 * This struct allows a configurator to provide block configuration information
 * to the HAL. Because configurator-generated configurations are platform
 * specific, the contents of this struct is subject to change between platforms
 * and/or HAL releases.
 */
typedef struct
{
    HPPASS_Type*                        base; //!< HPPASS base pointer
    cy_stc_hppass_cfg_t const*          hppass_config; //!< HPPASS config
    const mtb_hal_clock_t*              clock; //!< Clock resource
    uint8_t                             num_channels; //!< Number of channels
} mtb_hal_adc_configurator_t;

/**
 * @brief ADC channel object
 *
 * Application code should not rely on the specific contents of this struct.
 * They are considered an implementation detail which is subject to change
 * between platforms and/or HAL releases.
 */
typedef struct _mtb_hal_adc_channel_s   /* Struct given an explicit name to make the forward
                                           declaration above work */
{
    mtb_hal_adc_t*                      adc; //!< Parent ADC object
    uint8_t                             channel_idx; //!< Channel index
    /* channel_msk stores the bit position within the status register that reports this channel.
     * For channels 0-31 it maps to RESULT_STATUS; for channels 32-35 (v3 only) it maps to
     * RESULT_STATUS_2 with bit = (channel_idx - 32). uint32_t is sufficient for both cases. */
    uint32_t                            channel_msk;
    bool                                diff; //!< Differential mode
} mtb_hal_adc_channel_t;

#endif // defined(CY_IP_MXS40MCPASS)
