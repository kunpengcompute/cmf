# 版本说明书<a name="ZH-CN_TOPIC_0000002518526294"></a>

## 版本配套说明<a name="ZH-CN_TOPIC_0000002518229376"></a>

### 产品版本信息<a name="ZH-CN_TOPIC_0000002518389286"></a>

<a name="table62675726"></a>
<table><tbody><tr id="row41561572"><th class="firstcol" valign="top" width="42.17%" id="mcps1.1.3.1.1"><p id="p11044137"><a name="p11044137"></a><a name="p11044137"></a>产品名称</p>
</th>
<td class="cellrowborder" valign="top" width="57.830000000000005%" headers="mcps1.1.3.1.1 "><p id="p1597721693713"><a name="p1597721693713"></a><a name="p1597721693713"></a>Kunpeng BoostKit</p>
</td>
</tr>
<tr id="row24726251"><th class="firstcol" valign="top" width="42.17%" id="mcps1.1.3.2.1"><p id="p56669300"><a name="p56669300"></a><a name="p56669300"></a>产品版本</p>
</th>
<td class="cellrowborder" valign="top" width="57.830000000000005%" headers="mcps1.1.3.2.1 "><p id="p11923034"><a name="p11923034"></a><a name="p11923034"></a><span id="text06477240214"><a name="text06477240214"></a><a name="text06477240214"></a>25.3.0</span></p>
</td>
</tr>
<tr id="row1930811171892"><th class="firstcol" valign="top" width="42.17%" id="mcps1.1.3.3.1"><p id="p2030912172097"><a name="p2030912172097"></a><a name="p2030912172097"></a>软件名称</p>
</th>
<td class="cellrowborder" valign="top" width="57.830000000000005%" headers="mcps1.1.3.3.1 "><p id="p1730912179911"><a name="p1730912179911"></a><a name="p1730912179911"></a>CMF（Cache Management Framework，缓存管理框架）</p>
</td>
</tr>
<tr id="row5497143514612"><th class="firstcol" valign="top" width="42.17%" id="mcps1.1.3.4.1"><p id="p162251517551"><a name="p162251517551"></a><a name="p162251517551"></a>软件包版本</p>
</th>
<td class="cellrowborder" valign="top" width="57.830000000000005%" headers="mcps1.1.3.4.1 "><p id="p6225131165519"><a name="p6225131165519"></a><a name="p6225131165519"></a>1.1.0</p>
</td>
</tr>
</tbody>
</table>


### 与操作系统、编译器和CPU配套说明<a name="ZH-CN_TOPIC_0000002518389282"></a>

|操作系统|CPU类型|
|--|--|
|openEuler 22.03 LTS SP4|鲲鹏920新型号处理器|



### 病毒扫描结果<a name="ZH-CN_TOPIC_0000002549749137"></a>

不涉及。



## 版本使用注意事项<a name="ZH-CN_TOPIC_0000002549749133"></a>

### 使用注意事项<a name="ZH-CN_TOPIC_0000002518229368"></a>

请参见[《Kunpeng BoostKit 25.3.0 CMF 用户指南》](https://www.hikunpeng.com/document/detail/zh/kunpengai/cmf/kunpengai_cmf_06_0001.html)。



## V25.3.0<a name="ZH-CN_TOPIC_0000002518229370"></a>

### 更新说明<a name="ZH-CN_TOPIC_0000002518229372"></a>

CMF是基于鲲鹏硬件平台开发的缓存控制框架，由内核态驱动与命令行工具组成。内核态驱动与命令行工具通过ioctl进行交互。命令行工具先解析用户命令行参数，然后通过用户态API将解析后的命令行参数发送给内核态驱动，内核态驱动获取用户态参数后解析参数合法性，通过合法性校验后由硬件访问模块完成对硬件寄存器的查询与设置。

CMF通过变更硬件寄存器的值影响系统中L2 Cache（二级缓存）、L3 Cache（三级缓存）等资源的分配。


### 已解决的问题<a name="ZH-CN_TOPIC_0000002549869139"></a>

无


### 遗留问题<a name="ZH-CN_TOPIC_0000002549749131"></a>

无



## 版本配套文档<a name="ZH-CN_TOPIC_0000002549869137"></a>

### V25.3.0版本配套文档<a name="ZH-CN_TOPIC_0000002549869135"></a>

|  学习资源类别|  学习资源名称   |学习资源简介|
| ------------ | ------------ |------------ |
|  文档 | [版本说明书](./docs/release_notes.md) | 提供cmf每个发布版本的基础信息和特性更新信息。 |
|  文档 | [项目介绍](./docs/introduction.md) | 提供cmf的概念和架构。 |
|  文档 | [安装指南](./docs/installation_guide.md) | 提供cmf编译安装方法指导。 |
|  文档 | [文档说明](./docs/menu_cmf.md) | 文档说明。 |
|  文档 | [用户指南](./docs/user_guide.md) | 提供cmf快速入门指导。 |
|  文档 | [最佳实践](./docs/best_practices.md) | 提供cmf使用实践案例。 |

### 获取文档的方法<a name="ZH-CN_TOPIC_0000002518389284"></a>

您可以通过访问[开源仓](https://gitcode.com/boostkit/cmf)浏览和获取相关文档。



