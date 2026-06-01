# Best Practices

The Ascend 800I A3 inference server is used as an example. Set up the software environment and install the inference framework [vLLM-Ascend](https://github.com/vllm-project/vllm-ascend) by following instructions in the *CANN Installation Guide*. Contact Huawei technical engineers to obtain the *CANN Installation Guide*. After the setup is complete, load the CMF driver and enable the L2 I-cache/D-cache separation feature to accelerate inference.

## Binding Specified Threads to Cores

To improve CMF performance, bind specified threads to cores before customizing the L2 I-cache/D-cache separation settings.

When the Qwen 1.5B inference service is deployed, the server load is primarily constrained by the interrupt processing, main process, and Ascend Computing Language (AscendCL) thread modules. Given their varying characteristics, L2 I-cache/D-cache separation settings must be customized for them. [**Figure 1**](#module-specific-core-binding-of-npu-services) shows the core binding policy.

**Figure 1** Module-specific core binding of NPU services<a name="fig58751642412"></a><a id="module-specific-core-binding-of-npu-services"></a>
![](figures/module_specific_core_binding_of_npu_services.png "Module-specific core binding of NPU services")

## Querying the Thread IDs

Before binding cores, query the IDs of the main process and AscendCL thread.

- Query the main process ID in the NPU information. If the inference service is executed in a container, run the following commands in the container:

    ```bash
    THDNAME="acl_thread"
    THREADS=`ps -Te | grep ${THDNAME} | grep -v grep | awk '!a[$1]++' | awk '{print $1}'`
    ```

    Display the NPU process ID.

    ```bash
    echo $THREADS
    ```

    ![](figures/en-us_image_0000002484455174.png)

- Query the AscendCL thread ID.

    ```bash
    for THREAD_ID in ${ THREADS[@]}
    do
        ACL=`ps -Te | grep ${THREAD_ID} | grep acl_thread | grep -v grep | awk '!a[$1]++' | awk '{print $2}'`
    done
    ```

    Display the AscendCL thread ID.

    ```bash
    echo $ACL
    ```

    ![](figures/en-us_image_0000002516535129.png)

## Performing Core Binding

This section describes how to bind the main process, AscendCL threads, and NPU interrupts to cores.

NPU interrupts are categorized into two types:

- `dev*_sq_send_wq`: processes interrupt tasks of the sending queue.
- `dev*_sq_fair_wq`: processes interrupts for tasks that require fair scheduling.

The asterisk (*) indicates the NPU ID. For example, `dev2_sq_send_wq` and `dev2_sq_fair_wq` indicate the two interrupt queues of NPU 2.

`cpumask` is a mask value in hexadecimal format. Each bit value in the binary representation indicates a CPU core (from low to high: CPU core 0, CPU core 1, and so on). For example:

- `3` (0011 in binary): indicates that the interrupt is bound to CPU cores 0 and 1.
- `f` (1111 in binary): indicates that the interrupt is bound to CPU cores 0 to 3.

Core binding commands:

- Run the following commands to bind an interrupt to cores on the physical machine (for example, bind an interrupt of NPU 2 to CPU cores 80 and 81).

    ```bash
    echo "00000000,00000000,00000000,00000000,00000000,00000000,00000000,00010000,00000000,00000000" > /sys/devices/virtual/workqueue/dev2_sq_send_wq/cpumask
    echo "00000000,00000000,00000000,00000000,00000000,00000000,00000000,00020000,00000000,00000000" > /sys/devices/virtual/workqueue/dev2_sq_fair_wq/cpumask
    ```

- Run the following commands to bind the main process to cores on the physical machine (for example, bind the main process to CPU cores 82 and 83). If the inference service is executed in a container, run the following commands in the container:

    ```bash
    for THREAD_ID in ${THREADS[@]}
    do
        taskset -acp 82-83 ${THREAD_ID}
    done
    ```

- Run the following commands to bind AscendCL threads to cores on the physical machine (for example, bind AscendCL threads to CPU cores 84 and 85). If the inference service is executed in a container, run the following commands in the container:

    ```bash
    for THREAD_ID in ${ THREADS[@]}
    do
        ACL=`ps -Te | grep ${THREAD_ID} | grep acl_thread | grep -v grep | awk '!a[$1]++' | awk '{print $2}'`
        taskset -acp 84-85 ${ACL}
    done
    ```

## Setting the L2 I-Cache/D-Cache Separation Policy by Thread

Adopt different L2 I-cache/D-cache separation tuning policies for processes and threads.

The preceding core binding solution is used as an example. Configure L2 I-cache/D-cache separation for CPU cores 80 to 85 on the physical machine.

```bash
./devcman -m l2-restrict --start_cpu 80 --end_cpu 81 --d-mask 0xxxx --i-mask 0xxxx
./devcman -m l2-restrict --start_cpu 82 --end_cpu 83 --d-mask 0xxxx --i-mask 0xxxx
./devcman -m l2-restrict --start_cpu 84 --end_cpu 85 --d-mask 0xxxx --i-mask 0xxxx
```

In the preceding command example, `0xxxx` indicates the specific L2 I-cache/D-cache separation settings. For details, see [Setting the L2 I-Cache/D-Cache Configuration of CPU Cores](./user_guide.md#setting-the-l2-i-cached-cache-configuration-of-cpu-cores).
