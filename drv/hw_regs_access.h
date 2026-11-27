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
 * @file hw_regs_access.h
 * @brief Hisilicon HW registers access related definitions
 */

#ifndef HW_REGS_ACCESS_H
#define HW_REGS_ACCESS_H

#include <linux/module.h>

MODULE_LICENSE("GPL");

/**
 * Definition for core registers READ functions declarations
 */
#define READ_CORE_REG_FUNC_DECL(name) u64 cman_drv_##name##_read(void);

/**
 * Definition for core registers WRITE functions declarations
 */
#define WRITE_CORE_REG_FUNC_DECL(name) bool cman_drv_##name##_write(u64 val);

/**
 * Current Cache Size ID Register
 */
READ_CORE_REG_FUNC_DECL(ccsidr_el1)
WRITE_CORE_REG_FUNC_DECL(ccsidr_el1)

/**
 * Current Cache Size ID Register 2
 */
READ_CORE_REG_FUNC_DECL(ccsidr2_el1)
WRITE_CORE_REG_FUNC_DECL(ccsidr2_el1)

/**
 * Cache Size Selection Register
 */
READ_CORE_REG_FUNC_DECL(csselr_el1)
WRITE_CORE_REG_FUNC_DECL(csselr_el1)

/**
 * L2 I/D Partition Control Register
 */
READ_CORE_REG_FUNC_DECL(l2_partition_reg)
WRITE_CORE_REG_FUNC_DECL(l2_partition_reg)

/**
 * Memory Model Feature Register 2
 */
READ_CORE_REG_FUNC_DECL(memory_model_feature_reg)
WRITE_CORE_REG_FUNC_DECL(memory_model_feature_reg)

#endif /* HW_REGS_ACCESS_H */
