// SPDX-License-Identifier: GPL-2.0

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

/** @file cmanuapi_emu.h
 * @brief Emulation functionality for Kunpeng Cache Management driver calls
 *
 * @details Driver behaviour emulation without actual calls to CMAN driver, mostly for testing purposes.
 */

#if !defined(CMAN_UAPI_EMU_H)
#define CMAN_UAPI_EMU_H

#if defined(__cplusplus)
extern "C" {
#endif

#include "cmanuapi.h"

void fini_EMU(void);
int cman_uapi_init_EMU(void);
ssize_t cman_uapi_l2_partition_get_EMU(int cpu, unsigned long *dmask, unsigned long *imask);
ssize_t cman_uapi_l2_partition_set_EMU(int cpu, unsigned long dmask, unsigned long imask);
hw_info_ioctl_args_t cman_uapi_hw_info_EMU(void);
int cman_uapi_reset_l2_partition_EMU(int cpu);

#if defined(__cplusplus)
} /* extern "C" */
#endif

#endif /* CMAN_UAPI_EMU_H */
