project(cman)
cmake_minimum_required(VERSION 3.22)

# disable cmake warning regarding too new (and threfore unsupported) version of boost
set(Boost_NO_WARN_NEW_VERSIONS 1)
find_package(Boost)

set(CMAN_COMPILE_OPTIONS -Wall -Wno-error -Wno-error=format -Wuninitialized -Wundef -Wunused -Wdate-time
        -Wshadow -Wvla -Wdisabled-optimization -Wempty-body -Wignored-qualifiers -Wimplicit-fallthrough=3
        -Wtype-limits -Wshift-negative-value -Wframe-larger-than=8192 -Wshift-overflow=2
        -Wwrite-strings -Wmissing-format-attribute -Wformat-nonliteral -Wduplicated-cond -Wtrampolines -Wlogical-op
        -Wsuggest-attribute=format -Wduplicated-branches -Wmissing-include-dirs -Wformat-signedness -Wmissing-declarations
        -Wreturn-local-addr -Wredundant-decls -Wmissing-prototypes -Wstrict-prototypes)

option(ENABLE_COV "Enable code coverage" OFF)

# deps
add_subdirectory(drv)
add_subdirectory(uapi)