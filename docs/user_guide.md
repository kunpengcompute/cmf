# 用户指南<a name="ZH-CN_TOPIC_0000002549750035"></a>

## 基础用法<a name="ZH-CN_TOPIC_0000002549750041"></a>

提供CMF命令行工具的使用方法和参数介绍。

进入命令行工具所在的“build/uapi“文件夹内，执行**--help**命令可以查看所有参数。

```
./devcman --help
```

devcman命令参数如[**表 1** devcman命令参数说明](#devcman命令参数说明)所示。

**表 1** devcman命令参数说明<a id="devcman命令参数说明"></a>

|参数|范围|默认值|描述|
|--|--|--|--|
|-h/--help|-|-|打印所有参数用法信息。|
|-m/--mode|l2-restrict|l2-restrict|必选参数。当前仅支持l2-restrict，其他mode无效，若使用则打印错误日志。|
|-s/--start_cpu|可见核号，且不大于end_cpu|-|必选参数。起始核号，需保证start_cpu~end_cpu应为设置的CPU核范围。|
|-e/--end_cpu|可见核号，且不小于start_cpu|-|必选参数。结束核号，需保证start_cpu~end_cpu为设置CPU核范围。|
|--reset|-|-|当指定reset参数时，会根据mode及CPU核对指定CPU核的指定特性做复位。当前仅支持l2-restrict。|
|--d-mask|16进制字符串，0x0-0x3ff|0x0|L2D Cache掩码。|
|--i-mask|16进制字符串，0x0-0x3ff|0x0|L2I Cache掩码。|


提供CMF命令行工具的使用方法和参数介绍。
## 查询对应CPU核的L2 I/D配置<a name="ZH-CN_TOPIC_0000002549870039"></a>

使用CMF命令行工具查询对应CPU核的L2 I/D配置信息。

- 当命令行未指定“--reset“、“--i-mask“及“--d-mask“参数时为查询命令，需指定要查询的CPU核序列。例如查询CPU80\~119核：

    ```
    ./devcman -m l2-restrict --start_cpu 80 --end_cpu 119
    ```

- 若需查询单个CPU核，需要“start\_cpu=end\_cpu“的值为待查询CPU核号，例如查询CPU1核：

    ```
    ./devcman -m l2-restrict --start_cpu 1 --end_cpu 1
    ```

使用CMF命令行工具查询对应CPU核的L2 I/D配置信息。
## 设置对应CPU核的L2 I/D配置<a name="ZH-CN_TOPIC_0000002549870041"></a>

使用CMF命令行工具设置对应CPU核的L2 I/D配置信息。

当命令行未指定“--reset“，但指定“--i-mask“与“--d-mask“参数时，该命令为设置命令，需指定要设置的核号。

鲲鹏920新型号处理器的L2 Cache共有10路，“--i-mask“与“--d-mask“取值范围均为0x0\~0x3FF。若一个bit位对应数值为0，则表示允许在该路进行调度；反之为不允许。在进行设置时，“--i-mask“与“--d-mask“均应保证至少有2个bit位为0。

例如设置CPU80\~CPU81的L2 I Cache与L2 D Cache各8路进行调度（其中有6路重叠，各自独占2路）。因为0x300的二进制表示为0011 0000 0000，表示设置数据可在后8路上调度；0x3的二进制表示为0000 0000 0011，表示指令可在前8路上进行调度：

```
./devcman -m l2-restrict --start_cpu 80 --end_cpu 81 --d-mask 0x300 --i-mask 0x3
```

其中“--start\_cpu“和“--end\_cpu“为需设置的起始和终止CPU核号；若“--start\_cpu“和“--end\_cpu“一致则表示仅设置“--start\_cpu“核号的CPU。

使用CMF命令行工具设置对应CPU核的L2 I/D配置信息。
## 复位<a name="ZH-CN_TOPIC_0000002518230272"></a>

使用CMF命令行工具时指定“--reset“参数即可使用复位功能。

- 使用以下命令复位所有CPU核：

    ```
    ./devcman -m l2-restrict --reset --start_cpu 0 --end_cpu $(($(nproc) -1))
    ```

- 使用以下命令复位CPU核序列，则需要使用“--start\_cpu“和“--end\_cpu“指定核号范围，例如复位CPU80\~119：

    ```
    ./devcman -m l2-restrict --reset --start_cpu 80 --end_cpu 119
    ```

- 若需复位单个CPU核，则将“start\_cpu=end\_cpu“的值为待查询CPU核，例如复位CPU1：

    ```
    ./devcman -m l2-restrict --reset --start_cpu 1 --end_cpu 1
    ```

使用CMF命令行工具时指定“--reset“参数即可使用复位功能。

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