# CMF介绍

## 项目介绍

Cache Manage Framework（CMF）是基于鲲鹏硬件平台开发的缓存控制框架，由内核态驱动与命令行工具组成。
- 内核态驱动与命令行工具通过ioctl进行交互。
- 命令行工具解析用户命令行参数，通过用户态API将解析后命令发送给驱动API，驱动获取用户态参数后解析参数合法性，通过合法性校验后由硬件访问模块完成对硬件寄存器的查询与设置。

CMF通过变更硬件寄存器的值影响系统中L2 cache等资源的分配，以降低前端瓶颈。

## 目录结构

```text
cmf/
├── drv                        # 内核态驱动源码目录
│   ├── CMakeListx.txt         # 定义驱动模块的编译规则与依赖
│   ├── cman_drv.c             # 驱动主逻辑，实现 ioctl 接口与用户态通信
│   ├── cman_drv.h             # 驱动头文件，定义内部数据结构与函数声明
│   ├── hw_regs_access.c       # 封装硬件寄存器读写操作的具体实现
│   ├── hw_regs_access.h       # 硬件访问接口头文件，定义寄存器操作函数
│   ├── Makefile               # 配合内核构建系统编译驱动模块
│   ├── platform_info.c        # 获取与解析当前 CPU 平台信息的实现
│   └── platform_info.h        # 平台信息接口头文件，定义平台查询函数
├── uapi                       # 用户态API及工具源码
│   ├── CMakeListx.txt         # 定义用户态库及命令行工具的编译规则
│   ├── cmanuapi.c             # 用户态 API 实现，封装 ioctl 调用逻辑
│   ├── cmanuapi.h             # 用户态 API 头文件，供外部程序调用接口
│   └── devcman.cpp            # 命令行工具主程序，解析参数并调用 API
├── docs                       # 文档说明
│   ├── release_notes.md       # 版本说明书
│   ├── introduction.md        # 介绍
│   ├── installation_guide.md  # 安装指南
│   ├── menu_cmf.md            # 文档指南
│   ├── user_guide.md          # 用户指南
│   └── best_practices.md      # 最佳实践
├── CMakeListx.txt             # 项目构建配置文件
├── LICENSE                    # 开源许可证文件
├── CCBY                       # 开源文档许可证文件
└── README.md                  # 项目说明文档

```

## 版本说明

版本说明包含CMF本身的版本以及对应软硬件版本要求，具体请参见《[版本说明书](./docs/zh/release_notes.md)》。

## 学习文档

| 资源类别 | 资源名称 | 资源简介 |
| ----- | ---- |----- |
| 文档 | [版本说明书](./docs/zh/release_notes.md) | 提供CMF每个发布版本的基础信息和特性更新信息。 |
| 文档 | [项目介绍](./docs/zh/introduction.md) | 提供CMF的概念和架构。 |
| 文档 | [安装指南](./docs/zh/installation_guide.md) | 提供CMF编译安装方法指导。 |
| 文档 | [用户指南](./docs/zh/user_guide.md) | 提供CMF快速入门指导。 |
| 文档 | [最佳实践](./docs/zh/best_practices.md) | 提供CMF使用实践案例。 |

## 环境部署

为保证您可以顺利安全地使用CMF，请确保所使用的环境信息在本章节提供的已验证环境范围内，具体参考《[安装指南](./docs/zh/installation_guide.md)》。

## 快速入门

CMF的快速入门，包括命令参数说明、使用方法，请参见《[用户指南](./docs/zh/user_guide.md)》。

## 贡献声明

欢迎大家为社区做贡献，如果使用过程中有任何问题/建议，或者需要反馈特性需求和bug报告，可以提交issues联系我们，具体贡献方法可参考[这里](https://gitcode.com/boostkit/community/blob/master/docs/contributor/contributing.md)。同时也欢迎大家在[讨论专区](https://gitcode.com/boostkit/community/discussions)展开讨论交流。感谢您的支持。

## 许可证书

本项目采用GPL-2.0许可证，详见[LICENSE](./LICENSE)文件。
本项目文档适用CC-BY 4.0许可证，具体请参见[LICENSE](./CC-BY)文件。

## 致谢

CMF由华为公司的下列部门联合贡献：

鲲鹏计算Boostkit开发部
感谢来自社区的每一个PR，欢迎贡献CMF！
