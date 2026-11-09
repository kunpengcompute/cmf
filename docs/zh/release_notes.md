# 版本说明书

## 版本配套说明

### 产品版本信息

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

### 与操作系统和CPU配套说明

|操作系统|CPU类型|
|--|--|
|openEuler 22.03 LTS SP4|鲲鹏920新型号处理器|

### 病毒扫描结果

不涉及。

## 版本使用注意事项

### 使用注意事项

请参见《[用户指南](./user_guide.md)》。

## V25.3.0

### 更新说明

CMF是基于鲲鹏硬件平台开发的缓存管理框架，由内核态驱动与命令行工具组成。内核态驱动与命令行工具通过ioctl进行交互。命令行工具先解析用户命令行参数，然后通过用户态API将解析后的命令行参数发送给内核态驱动，内核态驱动获取用户态参数后校验参数合法性，通过合法性校验后由硬件访问模块完成对硬件寄存器的查询与设置。

CMF通过变更硬件寄存器的值影响系统中L2 Cache（二级缓存）、L3 Cache（三级缓存）等资源的分配。

### 已解决的问题

无

### 遗留问题

无

## 版本配套文档

### V25.3.0版本配套文档

| 文档名称 | 内容简介| 交付形式 |
| ------------ | ------------ |------------ |
| 《版本说明书》 | 提供CMF每个发布版本的基础信息和特性更新信息。 | 开源仓 |
| 《安装指南》 | 提供CMF编译安装方法指导。 | 开源仓 |
| 《用户指南》 | 提供CMF快速入门指导。 | 开源仓 |
| 《最佳实践》 | 提供CMF使用实践案例。 | 开源仓 |

### 获取文档的方法

您可以通过访问[开源仓](https://gitcode.com/boostkit/cmf)浏览和获取相关文档。

## 修订记录

| 文档版本 | 发布日期 | 修改说明 |
| :--- | :--- | :--- |
| 01 | 2026-06-30 | 第一次正式发布。 |
