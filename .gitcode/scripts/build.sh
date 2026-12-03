#!/bin/bash
set -e
mkdir build
#编译集群环境操作系统为HCE 2.0
printf '[hce2-updates]\nname=HCE 2.0 updates aarch64\nbaseurl=https://repo.huaweicloud.com/hce/2.0/updates/aarch64/\nenabled=1\ngpgcheck=0\n' > /etc/yum.repos.d/hce2-updates.repo
yum install -y "kernel-devel-$(uname -r)"
rpm -qa | grep kernel | sort
pushd build && cmake ../ && sudo make drv && sudo make -j16 && popd
