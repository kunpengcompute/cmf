# Cache Management Framework control driver

This kernel module is based on Kunpeng 920, 920B & 920C chips and provides some performance-sensitive chip parameters for adjustment.

## Environment

- Hardware: Based on HiSilicon Kunpeng 920, 920B & 920C

- OS: openEuler

## Build and install

```
make clean && make
sudo insmod cman.ko
```

To confirm the kernel module is installed successfully:

```
lsmod | grep cman
```

## Uninstall

```
sudo rmmod cman
```
