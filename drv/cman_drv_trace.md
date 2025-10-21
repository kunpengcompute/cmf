# Cache Management Framework control

This file gives a simple explanation on how to use eBPF-based trace file (cman_drv_trace.bt), which traces all the
"Cache Management Framework control" kernel driver function calls and their return values.

## Prerequisites

To use this trace file the one needs to install bpftrace (https://github.com/iovisor/bpftrace) utility and all its prerequisites.

## Usage

- Launch bpftrace with cman_drv_trace.bt in one terminal:

```
bpftrace cman_drv_trace.bt -o <output_filename>
```

- In other terminal launch application which uses Cache Management Framework control driver functionality.

- To finish tracing go to first terminal and press Ctrl^C.
