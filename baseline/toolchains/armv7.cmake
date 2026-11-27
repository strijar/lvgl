set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR armv7)
# Override on the command line for another installed ARM hard-float toolchain.
set(LACON_CROSS_PREFIX arm-linux-gnueabihf CACHE STRING "Compiler path/prefix")
set(CMAKE_C_COMPILER "${LACON_CROSS_PREFIX}-gcc")
set(CMAKE_CXX_COMPILER "${LACON_CROSS_PREFIX}-g++")
set(CMAKE_ASM_COMPILER "${LACON_CROSS_PREFIX}-gcc")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
# The compiler's sysroot is used automatically; an explicit CMAKE_SYSROOT is also supported.
