cmake_minimum_required(VERSION 3.16)
project(breathe VERSION 1.0.0 LANGUAGES CXX)

# C++20 标准 (ut 测试库需要)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 跨平台编译选项
if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# CPM.cmake 依赖管理
include(cmake/CPM.cmake)

# lyra 命令行解析库
CPMAddPackage(
    NAME lyra
    GITHUB_REPOSITORY bfgroup/Lyra
    GIT_TAG 1.7.0
)

# 主程序源文件
set(BREATHE_SOURCES
    src/main.cpp
    src/cli/cli.cpp
    src/breathing/session.cpp
    src/quotes/quotes.cpp
    src/reflection/reflection.cpp
    src/terminal/terminal.cpp
)

# 主可执行文件
add_executable(breathe ${BREATHE_SOURCES})
target_include_directories(breathe PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(breathe PRIVATE bfg::lyra)

# 测试配置（可选）
option(BUILD_TESTS "Build tests" ON)

if(BUILD_TESTS)
    enable_testing()
    
    # boost-ext/ut 测试库
    CPMAddPackage(
        NAME ut
        GITHUB_REPOSITORY boost-ext/ut
        GIT_TAG v2.1.0
    )
    
    # 测试源文件
    set(TEST_SOURCES
        tests/test_main.cpp
        tests/test_quotes.cpp
        tests/test_breathing.cpp
        tests/test_cli.cpp
    )
    
    add_executable(breathe_tests ${TEST_SOURCES}
        src/cli/cli.cpp
        src/breathing/session.cpp
        src/quotes/quotes.cpp
        src/reflection/reflection.cpp
        src/terminal/terminal.cpp
    )
    target_include_directories(breathe_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(breathe_tests PRIVATE bfg::lyra ut)
    
    add_test(NAME breathe_tests COMMAND breathe_tests)
endif()
