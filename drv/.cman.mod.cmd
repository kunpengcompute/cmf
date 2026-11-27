cmd_/workspace/cmf-fork/drv/cman.mod := printf '%s\n'   cman_drv.o platform_info.o hw_regs_access.o | awk '!x[$$0]++ { print("/workspace/cmf-fork/drv/"$$0) }' > /workspace/cmf-fork/drv/cman.mod
