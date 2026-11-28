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

#include "cmanuapi.h"

#include <errno.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

/* Driver-based implementation */

#define CMAN_MAGIC 'x'

#pragma pack(push, 8)
typedef struct l2_partition_ioctl_args {
    int cpu;
    unsigned long l2_partition_dmask;
    unsigned long l2_partition_imask;
} l2_partition_ioctl_args_t;
#pragma pack(pop)

#define CMAN_L2_PART_GET _IOWR(CMAN_MAGIC, 3, l2_partition_ioctl_args_t)
#define CMAN_L2_PART_SET _IOW(CMAN_MAGIC, 4, l2_partition_ioctl_args_t)
#define CMAN_VERSION _IOR(CMAN_MAGIC, 6, int)
#define CMAN_HW_INFO _IOR(CMAN_MAGIC, 12, hw_info_ioctl_args_t)
#define CMAN_RESET_L2_PART _IOW(CMAN_MAGIC, 14, int)

int fd = -1;
static hw_info_ioctl_args_t cman_uapi_hw_info_data;

static int open_cman_device(void) { return open("/dev/cman_dev", O_RDWR); }

static int cman_ioctl(unsigned long request, void *arg)
{
    int ret = ioctl(fd, request, arg);

    if (ret > 0) {
        errno = ret;
        return -1;
    }

    return ret;
}

static l2_partition_ioctl_args_t populate_l2_partition_ioctl_args(int cpu, unsigned long dmask, unsigned long imask)
{
    l2_partition_ioctl_args_t args;

    args.cpu = cpu;
    args.l2_partition_dmask = dmask;
    args.l2_partition_imask = imask;

    return args;
}

static void fini_DRV(void)
{
    close(fd);
    fd = -1;
}

static int cman_uapi_init_DRV(void)
{
    int e = 0, version = 0;
    errno = 0;
    hw_info_ioctl_args_t args;

    fd = open_cman_device();
    if (fd < 0) {
        switch (errno) {
            case EBUSY: break;
            case EMFILE: break;
            default: errno = ENODEV;
        }
        return -1;
    }

    e = cman_ioctl(CMAN_VERSION, &version);

    if (e) {
        int saved_errno = errno;

        fini_DRV();
        errno = saved_errno;
        return -1;
    }

    if (version != CMANUAPI_VER) {
        fini_DRV();
        errno = EBADF;
        return -1;
    }

    e = cman_ioctl(CMAN_HW_INFO, &args);
    if (e) {
        int saved_errno = errno;

        fini_DRV();
        errno = saved_errno;
        return -1;
    }
    cman_uapi_hw_info_data = args;

    return 0;
}

static ssize_t cman_uapi_l2_partition_get_DRV(int cpu, unsigned long *dmask, unsigned long *imask)
{
    int e = 0, result = 0;
    errno = 0;

    if (dmask == NULL || imask == NULL) {
        errno = EINVAL;
        return -1;
    }

    l2_partition_ioctl_args_t args = populate_l2_partition_ioctl_args(cpu, 0, 0);

    e = cman_ioctl(CMAN_L2_PART_GET, &args);
    if (e) {
        result = -1;
    } else {
        *dmask = args.l2_partition_dmask;
        *imask = args.l2_partition_imask;
    }
    return result;
}

static ssize_t cman_uapi_l2_partition_set_DRV(int cpu, unsigned long dmask, unsigned long imask)
{
    int e = 0, result = 0;
    errno = 0;

    l2_partition_ioctl_args_t args = populate_l2_partition_ioctl_args(cpu, dmask, imask);

    e = cman_ioctl(CMAN_L2_PART_SET, &args);
    if (e)
        result = -1;

    return result;
}

static hw_info_ioctl_args_t cman_uapi_hw_info_DRV(void) { return cman_uapi_hw_info_data; }

static int cman_uapi_reset_l2_partition_DRV(int cpu)
{
    int e = 0, result = 0;
    errno = 0;

    e = cman_ioctl(CMAN_RESET_L2_PART, &cpu);
    if (e)
        result = -1;

    return result;
}

typedef int (*cman_uapi_init_t)(void);
typedef ssize_t (*cman_uapi_l2_partition_get_t)(int cpu, unsigned long *dmask, unsigned long *imask);
typedef ssize_t (*cman_uapi_l2_partition_set_t)(int cpu, unsigned long dmask, unsigned long imask);
typedef hw_info_ioctl_args_t (*cman_uapi_hw_info_t)(void);
typedef int (*cman_uapi_reset_l2_partition_t)(int cpu);
typedef void (*fini_t)(void);

static struct {
    cman_uapi_init_t cman_uapi_init;
    cman_uapi_l2_partition_get_t cman_uapi_l2_partition_get;
    cman_uapi_l2_partition_set_t cman_uapi_l2_partition_set;
    cman_uapi_hw_info_t cman_uapi_hw_info;
    cman_uapi_reset_l2_partition_t cman_uapi_reset_l2_partition;
    fini_t fini;
} dispatch;

int cman_uapi_init(void)
{
    static int initialized = 0;
    int ret = 0;
    static pthread_mutex_t initialization_lock = PTHREAD_MUTEX_INITIALIZER;

    if (!initialized) {
        pthread_mutex_lock(&initialization_lock);
        if (!initialized) {
            {
                dispatch.cman_uapi_init = cman_uapi_init_DRV;
                dispatch.cman_uapi_l2_partition_get = cman_uapi_l2_partition_get_DRV;
                dispatch.cman_uapi_l2_partition_set = cman_uapi_l2_partition_set_DRV;
                dispatch.cman_uapi_hw_info = cman_uapi_hw_info_DRV;
                dispatch.cman_uapi_reset_l2_partition = cman_uapi_reset_l2_partition_DRV;
                dispatch.fini = fini_DRV;
            }

            ret = dispatch.cman_uapi_init();
            initialized = 1;
        }
        pthread_mutex_unlock(&initialization_lock);
    }

    return ret;
}

int check_initialized(void)
{
    if (fd < 0) {
        errno = EIDRM;
        return -1;
    }

    return 0;
}

static void fini(void) __attribute__((destructor));

static void fini(void)
{
    if (check_initialized() < 0)
        return;

    return dispatch.fini();
}

ssize_t cman_uapi_l2_partition_get(int cpu, unsigned long *dmask, unsigned long *imask)
{
    if (check_initialized() < 0)
        return -1;

    return dispatch.cman_uapi_l2_partition_get(cpu, dmask, imask);
}

ssize_t cman_uapi_l2_partition_set(int cpu, unsigned long dmask, unsigned long imask)
{
    if (check_initialized() < 0)
        return -1;

    return dispatch.cman_uapi_l2_partition_set(cpu, dmask, imask);
}

hw_info_ioctl_args_t cman_uapi_hw_info(void)
{
    hw_info_ioctl_args_t error_ret = {.l2_segment_size = -1, .l2_capacity = 0};

    if (check_initialized() < 0)
        return error_ret;

    return dispatch.cman_uapi_hw_info();
}

int cman_uapi_reset_l2_partition(int cpu)
{
    if (check_initialized() < 0)
        return -1;

    return dispatch.cman_uapi_reset_l2_partition(cpu);
}
