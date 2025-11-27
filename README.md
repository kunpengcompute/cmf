# 项目介绍
Cache Manage Framework（CMF）是基于鲲鹏硬件平台开发的缓存控制框架，由内核态驱动与命令行工具组成。
- 内核态驱动与命令行工具通过ioctl进行交互。
- 命令行工具解析用户命令行参数，通过用户态API将解析后命令发送给驱动API，驱动获取用户态参数后解析参数合法性，通过合法性校验后由硬件访问模块完成对硬件寄存器的查询与设置。

CMF通过变更硬件寄存器的值影响系统中L2 cache等资源的分配，以降低前端瓶颈。

# 版本说明
|  CMF|  特性   |
| ------------ | ------------ |
|  v1.0.0 | 新增L2 cache I/D分离特性，在算子下发方面有加速效果 |

# 环境部署
## 环境要求
为保证您可以顺利安全地使用CMF，请确保所使用的环境信息在本章节提供的已验证环境范围内。

- 硬件环境

|  项目 | 配置 |
| ------------ | ------------ |
|  CPU | 920新型号 |

- BIOS配置项

|  配置项 | 配置值 |配置路径|
| ------------ | ------------ | ------------ |
|  CPU | Performance |Advanced -> Power And Performance Configuration -> Power Policy -> Performance |
|  LPI | Disabled |Advanced -> Power And Performance Configuration -> Power Policy -> Performance |

- 操作系统

|  项目 | 版本 |
| ------------ | ------------ |
|  openEuler | 22.03 SP4 |
|  内核 | 5.10 |

- 软件版本

| 项目  | 版本  |
| ------------ | ------------ |
|  cmake | >= 3.22  |




## 编译步骤
步骤1 安装编译工具。

```
yum install -y gcc g++ make cmake boost-devel
```
步骤2 安装内核源码。OS内核可直接使用yum安装内核源码。

查看当前环境内核版本。

```
uname -a
```
回显如下。

```
Linux localhost.localdomain 5.10.0-216.0.0.115.oe2203sp4.aarch64 #1 SMP Thu Jun 27 15:22:10 CST 2024 aarch64 aarch64 aarch64 GNU/Linux
```
可以看到当前内核版本为5.10.0-216.0.0.115.oe2203sp4。安装对应版本的内核源码。

```
yum install kernel-devel-5.10.0-216.0.0.115.oe2203sp4
```

步骤3 编译驱动文件。
1. 进入CMF源码路径后创建“build”文件夹。

```
mkdir build
```

2. 进入创建的“build”文件夹。

```
cd build
```

3. 生成构建脚本。

```
cmake ..
```

4. 编译生成驱动文件。

```
make drv
```
    
5. 编译生成命令行工具。

```
make -j
```
编译生成的驱动文件cman.ko在CMF根目录下的“drv”文件夹内，命令行工具devcman位于“build/uapi”文件夹内。

## 驱动使用说明
- 查看驱动是否加载。
```
lsmod | grep cman
```
- 驱动加载命令。
进入cman.ko所在的目录“drv”下。
```
cd drv
```
2.加载驱动。
```
insmod ./cman.ko
```
- 驱动卸载命令。
```
rmmod -s cman
```

# 工具使用

## 基础用法
执行--help命令可以查看所有参数。
```
./devcman --help
```
devcman命令参数如下表所示。
|  参数 | 范围 |默认值 |描述 |
| ------------ | ------------ | ------------ | ------------ |
|  -h/--help | - | - | 打印所有参数用法信息。 |
|  -m/--mode | l2-restrict | l2-restrict | 必选参数。当前仅支持l2-restrict，其他mode无效，若使用则打印错误日志。 |
|  -s/--start_cpu | 可见核号，且不大于end_cpu | - | 必选参数。起始核号，需保证start_cpu~end_cpu为设置的CPU范围。 |
|  -e/--end_cpu | 可见核号，且不小于start_cpu | - | 必选参数。结束核号，需保证start_cpu~end_cpu为设置CPU范围。 |
|  --reset | - | - | 当指定reset参数时，会根据mode及CPU对指定CPU的指定特性做复位。当前仅支持l2-restrict。 |
|  --d-mask | 16进制字符串，0x0-0x3ff | 0x0 | L2D cache掩码。 |
|  --i-mask | 16进制字符串，0x0-0x3ff | 0x0 | L2I cache掩码。 |

## 查询对应CPU的L2 I/D配置
当命令行未指定“--reset”及“--i/d-mask”参数时为查询命令，需指定要查询的CPU序列。例如查询CPU80~119核：
```
./devcman -m l2-restrict --start_cpu 80 --end_cpu 119
```
若需查询单个CPU核，需要“start_cpu=end_cpu”的值为待查询CPU核号，例如查询CPU核心1：
```
./devcman -m l2-restrict --start_cpu 1 --end_cpu 1
```

## 设置对应CPU的L2 cache I/D分离配置

当命令行未指定“--reset”，但指定“--i/d-mask”参数时为设置命令，需指定要设置的核号。
鲲鹏920新型号处理器的L2 cache共有10路，“i-mask”与“d-mask”取值范围均为0x0 - 0x3FF。若一个bit位对应数值为0，则表示允许在该路进行调度；反之为不允许。在进行设置时，“i-mask”与“d-mask”均应保证至少有2个bit位为0。
例如设置CPU80至CPU81的 L2 I cache与L2 D cache各8路：
```
./devcman -m l2-restrict --start_cpu 80 --end_cpu 81 --d-mask 0x300 --i-mask 0x3
```
其中“--start_cpu”和“--end_cpu”为需设置的起始和终止CPU核号；若“--start_cpu”和“--end_cpu”则表示仅设置“--start_cpu”核号的CPU。

## 参考示例
以昇腾800I A3 推理服务器为例，参考[CANN安装指南](https://www.hiascend.com/document/detail/zh/CANNCommunityEdition/83RC1alpha001/softwareinst/instg/instg_quick.html?Mode=PmIns&OS=Debian&Software=cannToolKit)进行软件环境的搭建并安装推理框架[vLLM-Ascend](https://github.com/vllm-project/vllm-ascend)。搭建完成后，即可加载CMF驱动并使能L2 cache I/D分离特性进行推理加速。

### 指定线程绑核
CMF依赖分线程绑核以取得更佳收益，因此需要对指定线程绑核后进行定制化L2 I/D分离设置。
在部署Qwen 1.5b推理服务时，服务端负载主要集中于中断处理、主进程及ACL线程这三个功能模块。因各功能模块特征不同，需为它们配置不同的L2 I/D分离配比。

#### 线程ID查询
- 主进程ID可以通过NPU信息查询。若推理服务在容器中执行，则以下命令在容器内执行，否则在物理机上执行。
```
THDNAME="acl_thread"
THREADS=`ps -Te | grep ${THDNAME} | grep -v grep | awk '!a[$1]++' | awk '{print $1}'`
```
显示NPU的线程号。
```
echo $THREADS
```

- ACL子线程ID查询命令。
```
for THREAD_ID in ${ THREADS[@]}
do
    ACL=`ps -Te | grep ${THREAD_ID} | grep acl_thread | grep -v grep | awk '!a[$1]++' | awk '{print $2}'`
done
```
显示ACL的线程号。
```
echo $ACL
```

#### 执行绑核
NPU中断包括以下两部分：
- “dev*_sq_send_wq”处理发送队列的中断任务。
- “dev*_sq_fair_wq”处理需要公平调度的任务的中断。
其中“*”部分表示NPU编号，例如dev2_sq_send_wq与dev2_sq_fair_wq分别表示NPU2对应的两个中断队列。
cpumask为一个掩码值，其格式为16进制，其二进制表示的每一个bit位代表一个CPU核心（从低到高依次为CPU0、CPU1、...），例如：
- 3 （二进制0011），表示将中断绑定到CPU0与CPU1。
- f （二进制1111），表示将中断绑定到CPU0-CPU3。
中断绑核命令：
- 在物理机上执行中断绑核命令，（例如将NPU2的中断绑定在CPU80、81）。
```
echo "00000000,00000000,00000000,00000000,00000000,00000000,00000000,00010000,00000000,00000000" > /sys/devices/virtual/workqueue/dev2_sq_send_wq/cpumask

echo "00000000,00000000,00000000,00000000,00000000,00000000,00000000,00020000,00000000,00000000" > /sys/devices/virtual/workqueue/dev2_sq_fair_wq/cpumask
```
- 主进程绑核命令（例如将主进程绑定在CPU82、83），若推理服务在容器中执行，则以下命令在容器内执行，否则在物理机上执行。
```
for THREAD_ID in ${ THREADS[@]}
do
    taskset -acp 82-83 ${THREAD_ID}
done
```
- ACL子线程绑核命令（例如将ACL子线程绑定在CPU84、85），若推理服务在容器中执行，则以下命令在容器内执行，否则在物理机上执行。
```
for THREAD_ID in ${ THREADS[@]}
do
    ACL=`ps -Te | grep ${THREAD_ID} | grep acl_thread | grep -v grep | awk '!a[$1]++' | awk '{print $2}'`
    taskset -acp 84-85 ${ACL}
done
```

- 对不同进程/线程采用不同的L2 I/D分离调优，以上述步骤中举例绑核方案为例，在物理机上对CPU81-85进行L2 I/D分离配置。

```
./devcman -m l2-restrict --start_cpu 80 --end_cpu 81 --d-mask 0xxxx --i-mask 0xxxx
./devcman -m l2-restrict --start_cpu 82 --end_cpu 83 --d-mask 0xxxx --i-mask 0xxxx
./devcman -m l2-restrict --start_cpu 84 --end_cpu 85 --d-mask 0xxxx --i-mask 0xxxx
```


## 复位
使用CMF命令行工具时指定“--reset”参数即可使用复位功能。
- 复位所有CPU：
```
./devcman -m l2-restrict --start_cpu 0 --end_cpu $(($(nproc) -1))
```
- 复位CPU序列，则需要使用“--start_cpu”和“--end_cpu”指定核号范围，例如复位CPU80~119：
```
./devcman -m l2-restrict --reset --start_cpu 80 --end_cpu 119
```
- 若需复位单个CPU，需要“start_cpu=end_cpu”的值为待查询CPU，例如复位CPU1：
```
./devcman -m l2-restrict --reset --start_cpu 1 --end_cpu 1
```

# 贡献指南
如果使用过程中有任何问题，或者需要反馈特性需求和bug报告，可以提交issues联系我们，具体贡献方法可参考[这里](https://gitcode.com/boostkit/community/blob/master/docs/contributor/contributing.md)。

# 许可证书
GPL-2.0