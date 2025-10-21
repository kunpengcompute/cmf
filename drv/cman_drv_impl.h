/* SPDX-License-Identifier: GPL-2.0 */

/**
 * Copyright (C) 2025 Huawei Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, see <https://www.gnu.org/licenses/>.
 *
 * @file cman_drv_impl.h
 * @brief Kunpeng Cache Management kernel driver implementation definitions
 */

#ifndef CMAN_DRV_IMPL_H
#define CMAN_DRV_IMPL_H

MODULE_LICENSE("GPL");

/**
 * Spinlock variable used by Kunpeng Cache Management kernel driver.
 */
extern spinlock_t cman_lock;

#endif /* CMAN_DRV_IMPL_H */