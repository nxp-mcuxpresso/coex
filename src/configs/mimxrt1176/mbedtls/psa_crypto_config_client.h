/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * The BSD-3-Clause license can be found at https://spdx.org/licenses/BSD-3-Clause.html
 */

#ifndef PSA_CRYPTO_CONFIG_CLIENT_H
#define PSA_CRYPTO_CONFIG_CLIENT_H

#if defined(CONFIG_WPA_SUPP_MBEDTLS) && (CONFIG_WPA_SUPP_MBEDTLS == 1)
/* wpa_supplicant psa crypto extend config */
#include "wpa_supp_tf_psa_crypto_config.h"
#else
#include "FreeRTOS.h"

#define MBEDTLS_PLATFORM_MEMORY
#define MBEDTLS_PLATFORM_STD_CALLOC pvPortCalloc
#define MBEDTLS_PLATFORM_STD_FREE   vPortFree
#endif /* CONFIG_WPA_SUPP_MBEDTLS */

#endif /* PSA_CRYPTO_CONFIG_CLIENT_H */
