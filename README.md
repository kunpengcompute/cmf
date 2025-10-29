# CMAN: Kunpeng Cache Management Framework

# Building from source
In case the library is shipped in source form it needs to be built first. For binary distribution, skip this step and go to Setup step below.

## Prerequisites
1. cmake >= 3.22
```
sudo dnf install cmake
```
2. Static version of libstdc++
```
sudo dnf install libstdc++-static
```
3. Kernel headers
```
sudo dnf install kernel-devel-`uname -r`
```

## Building with cmake

### Release target

1. Create the build directory
```
mkdir build
pushd build
```

2. Configure the project
```
cmake -DCMAKE_BUILD_TYPE=Release ..
```

3. Build the library, tests and examples
```
make
popd
```

### Minimal target

This target does not contain extra dependencies required for testing purposes.

1. Create the build directory
```
mkdir build
pushd build
```

2. Configure the project
```
cmake -DCMAKE_BUILD_TYPE=MinSizeRel ..
```

3. Build the library and examples
```
make minimal
popd
```

# Setup and usage

1. Build and install the driver
```
pushd build
make drv
make drv-install
```
This step also assumes that sudo is configured for the current user.

# Known issues and limitations
The code was tested on Kunpeng 920, 920B & 920C openEuler releases 20.09, 22.03 & 24.03, kernel versions 4.19.90, 4.19.140, 5.10.0, 6.4.0 and 6.6.0 with different page sizes: 4KB, 16KB & 64KB.

1. Limitation: only one process at a time can use the library.
