# 用户指南<a name="ZH-CN_TOPIC_0000002549750035"></a>

## 基础用法<a name="ZH-CN_TOPIC_0000002549750041"></a>

CMF命令行工具的使用方法和参数介绍。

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


## 设置对应CPU核的L2 I/D配置<a name="ZH-CN_TOPIC_0000002549870041"></a>

使用CMF命令行工具设置对应CPU核的L2 I/D配置信息。

当命令行未指定“--reset“，但指定“--i-mask“与“--d-mask“参数时，该命令为设置命令，需指定要设置的核号。

鲲鹏920新型号处理器的L2 Cache共有10路，“--i-mask“与“--d-mask“取值范围均为0x0\~0x3FF。若一个bit位对应数值为0，则表示允许在该路进行调度；反之为不允许。在进行设置时，“--i-mask“与“--d-mask“均应保证至少有2个bit位为0。

例如设置CPU80\~CPU81的L2 I Cache与L2 D Cache各8路进行调度（其中有6路重叠，各自独占2路）。因为0x300的二进制表示为0011 0000 0000，表示设置数据可在后8路上调度；0x3的二进制表示为0000 0000 0011，表示指令可在前8路上进行调度：

```
./devcman -m l2-restrict --start_cpu 80 --end_cpu 81 --d-mask 0x300 --i-mask 0x3
```

其中“--start\_cpu“和“--end\_cpu“为需设置的起始和终止CPU核号；若“--start\_cpu“和“--end\_cpu“一致则表示仅设置“--start\_cpu“核号的CPU。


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
