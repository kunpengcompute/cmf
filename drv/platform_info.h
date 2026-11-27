/* SPDX-License-Identifier: GPL-2.0 */

/*
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * All rights reserved.
 *
 * Licensed under the GNU General Public License v2.0 only (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * https://www.gnu.org/licenses/old-licenses/gpl-2.0-standalone.html
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
/**
 *
 * @file platform_info.h
 * @brief Hisilicon platform specific definitions
 */

#ifndef PLATFORM_INFO_H
#define PLATFORM_INFO_H

#include <linux/module.h>

MODULE_LICENSE("GPL");

/**
 * Definitions for CPU part IDs of newest LinxiCores
 * Note: these may be added to newer kernels (see arm64/include/asm/cputype.h)
 */
#define HISI_CPU_PART_LC9100 0xD02
#define HISI_CPU_PART_LC9200 0xD03

#define L2_PARTITION_MAX_CWS 32

/** @struct hw_capabilities
 *  @brief  Struct containing hardware capabilities.
 */
typedef struct hw_capabilities {
    u64 cpu_part;
    struct {
        u64 cws_num;
        u64 max_mask;
        s64 restrict_granularity;
        u64 capacity;
        u64 cacheline_sz;
    } l2;
} hisi_hw_caps_t;

extern hisi_hw_caps_t hisi_hw_caps;

/**
 * Checks whether provided `cpu` is online.
 *
 * @param  cpu CPU to be checked.
 * @return     True in case CPU is online. False - otherwise.
 */
bool cman_drv_is_cpu_online(s32 cpu);

/**
 * Sets platform specific constants depending on underlying HW.
 *
 * @return 0 in case of successfull constants setting,
 *         -EIO in case error during write to one of HW registers.
 *         -ENOSYS in case driver is launched on unsupported platform.
 */
s32 cman_drv_platform_info_init(void);

#endif /* PLATFORM_INFO_H */
