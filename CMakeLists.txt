cmake_minimum_required(VERSION 3.10)
project(BigIntegerLibrary)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 编译选项
if(MSVC)
    # MSVC编译器选项
    add_compile_options(/W4 /WX)
else()
    # GCC和Clang编译器选项
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# 添加源文件
add_library(BigInteger SHARED
    BigInteger.cpp
)

# 添加头文件目录
target_include_directories(BigInteger PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 添加测试可执行文件
add_executable(test_big_integer
    test_big_integer.cpp
)

# 链接BigInteger库
target_link_libraries(test_big_integer PRIVATE
    BigInteger
)

# 安装目标
install(TARGETS BigInteger
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES BigInteger.h
    DESTINATION include
)

# 启用测试
enable_testing()
add_test(NAME test_big_integer COMMAND test_big_integer)