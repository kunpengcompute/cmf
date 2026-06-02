# Installation Guide

## Environment Requirements

To use CMF smoothly, ensure that your environment is one of the verified environments provided in this section.

**Hardware Environments<a name="section19465191431714"></a>**

|Item|Configuration|
|--|--|
|CPU|New Kunpeng 920 processor model|

**OS Requirements<a name="section6534163222819"></a>**

|Item|Version|
|--|--|
|openEuler|22.03 LTS SP4|
|Kernel|5.10|

**BIOS Configuration Items<a name="section168736117319"></a>**

|Configuration Item|Value|Path|
|--|--|--|
|Power Policy|Performance|<code>Advanced</code> > <code>Power And Performance Configuration</code> > <code>Power Policy</code> > <code>Performance</code>|
|LPI|Disabled|<code>Advanced</code> > <code>Power And Performance Configuration</code> > <code>CPU PM Control</code> > <code>LPI</code> > <code>Disabled</code>|

## Compiling CMF

Obtain the CMF source code and compile and install CMF as instructed in this section.

**Obtaining the Source Code<a name="section6268501198"></a>**

Run the following command to obtain the CMF source code:

```bash
git clone --branch v1.0.0 --depth 1 https://gitcode.com/boostkit/cmf.git
```

**Compilation Procedure<a name="section81851121518"></a>**

1. Install the complier.

    ```bash
    yum install -y gcc g++ make cmake boost-devel
    ```

2. Install the kernel source code. Use `yum` to install the OS kernel source code.
    1. Check the kernel version of the current environment.

        ```bash
        uname -a
        ```

        The command output is as follows:

        ```bash
        Linux localhost.localdomain 5.10.0-216.0.0.115.oe2203sp4.aarch64 #1 SMP Thu Jun 27 15:22:10 CST 2024 aarch64 aarch64 aarch64 GNU/Linux
        ```

        The current kernel version is `5.10.0-216.0.0.115.oe2203sp4`.

    2. Install the kernel source code of the corresponding version.

        ```bash
        yum install kernel-devel-5.10.0-216.0.0.115.oe2203sp4
        ```

3. Compile the driver file.
    1. Go to the CMF source code path and create a `build` folder.

        ```bash
        mkdir build
        ```

    2. Go to the `build` folder.

        ```bash
        cd build
        ```

    3. Generate the build script.

        ```bash
        cmake ..
        ```

    4. Compile and generate the driver file.

        ```bash
        make drv
        ```

    5. Compile and generate the command line tool.

        ```bash
        make -j
        ```

        The driver file `cman.ko` is stored in the `drv` folder in the CMF root directory, and the command line tool devcman is stored in the `build/uapi` folder.

**Driver Usage Description<a name="section895919131533"></a>**

- Command for checking whether the driver is loaded

    ```bash
    lsmod | grep cman
    ```

    If the driver is successfully loaded, the following information is displayed.

    ![](figures/en-us_image_0000002518390200.png)

    If the driver is not loaded, no information is displayed.

- Command for loading the driver
    1. Go to the `drv` directory where the `cman.ko` file is stored.

        ```bash
        cd drv
        ```

    2. Loads the driver.

        ```bash
        insmod ./cman.ko
        ```

- Command for uninstalling the driver

    ```bash
    rmmod -s cman
    ```
