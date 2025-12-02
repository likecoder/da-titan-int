cmake_minimum_required(VERSION 3.10)
project(BigIntegerLibrary)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加BigInteger库
add_library(BigInteger SHARED
    BigInteger.cpp
)

# 包含头文件目录
target_include_directories(BigInteger PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 添加测试可执行文件
add_executable(BigIntegerTest
    test.cpp
)

# 链接BigInteger库到测试可执行文件
target_link_libraries(BigIntegerTest PUBLIC
    BigInteger
)

# 启用测试
enable_testing()
add_test(NAME BigIntegerTest COMMAND BigIntegerTest)

# 安装目标
install(TARGETS BigInteger
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES BigInteger.h
    DESTINATION include
)