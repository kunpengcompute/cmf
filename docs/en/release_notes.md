# Release Notes

## Version Mapping

### Product Version Information

<a name="table62675726"></a>
<table><tbody><tr id="row41561572"><th class="firstcol" valign="top" width="42.17%" id="mcps1.1.3.1.1"><p id="p11044137"><a name="p11044137"></a><a name="p11044137"></a>Product Name</p>
</th>
<td class="cellrowborder" valign="top" width="57.830000000000005%" headers="mcps1.1.3.1.1 "><p id="p1597721693713"><a name="p1597721693713"></a><a name="p1597721693713"></a>Kunpeng BoostKit</p>
</td>
</tr>
<tr id="row24726251"><th class="firstcol" valign="top" width="42.17%" id="mcps1.1.3.2.1"><p id="p56669300"><a name="p56669300"></a><a name="p56669300"></a>Product Version</p>
</th>
<td class="cellrowborder" valign="top" width="57.830000000000005%" headers="mcps1.1.3.2.1 "><p id="p11923034"><a name="p11923034"></a><a name="p11923034"></a><span id="text06477240214"><a name="text06477240214"></a><a name="text06477240214"></a>25.3.0</span></p>
</td>
</tr>
<tr id="row1930811171892"><th class="firstcol" valign="top" width="42.17%" id="mcps1.1.3.3.1"><p id="p2030912172097"><a name="p2030912172097"></a><a name="p2030912172097"></a>Software Name</p>
</th>
<td class="cellrowborder" valign="top" width="57.830000000000005%" headers="mcps1.1.3.3.1 "><p id="p1730912179911"><a name="p1730912179911"></a><a name="p1730912179911"></a>Cache Management Framework (CMF)</p>
</td>
</tr>
<tr id="row5497143514612"><th class="firstcol" valign="top" width="42.17%" id="mcps1.1.3.4.1"><p id="p162251517551"><a name="p162251517551"></a><a name="p162251517551"></a>Software Package Version</p>
</th>
<td class="cellrowborder" valign="top" width="57.830000000000005%" headers="mcps1.1.3.4.1 "><p id="p6225131165519"><a name="p6225131165519"></a><a name="p6225131165519"></a>1.1.0</p>
</td>
</tr>
</tbody>
</table>

### OS, CPU, and Compiler

|OS|CPU|
|--|--|
|openEuler 22.03 LTS SP4|New Kunpeng 920 processor model|

### Virus Scan Results

N/A

## Important Notes

### Precautions

For details, see [User Guide](./user_guide.md).

## V25.3.0

### Change Description

CMF is developed based on the Kunpeng hardware platform. It consists of a kernel-space driver and a command line tool. The kernel-space driver interacts with the command line tool through ioctl. The command line tool parses user command line parameters and sends the parsed parameters to the kernel-space driver through the user-space API. Then, the driver verifies the validity of the parameters. After the parameters pass the validity check, the hardware access module queries and sets hardware registers.

CMF modifies hardware registers to control the allocation of system resources such as the L2 cache.

### Resolved Issues

None

### Known Issues

None

## Related Documentation

### V25.3.0 Documentation

|  Resource Name  |Resource Description| Delivery Method |
| ------------ | ------------ |------------ |
| Release Notes| Provides basic information and feature updates of each CMF version.| Open-source repository |
| Installation Guide| Describes how to compile and install CMF. |Open-source repository |
| User Guide| Provides a quick start guide for CMF. |Open-source repository |
| Best Practices| Provides best practices of using CMF. |Open-source repository |

### Obtaining Documentation

Visit the [open-source repository](https://gitcode.com/boostkit/cmf) to view or download related documents.
