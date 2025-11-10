cmake_minimum_required(VERSION 3.10)
set(PROJECT_NAME hello)
project(${PROJECT_NAME} LANGUAGES CXX)


# ============= 全局选项 =============
# 可配置选项： 加载到缓存中的，cmake后就存在， 想重新设置，得删除 （第一次配置时写入缓存）
# option(<变量名> "<帮助说明>" <初始默认值>) (到底是什么选项，后面是用代码实现的)
option(BUILD_TESTS "Build unit tests" ON)


# ============= Qt & 自动处理 =============
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_SOURCE_DIR}/resource/ui)


# 统一输出目录（可选）
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 查找核心 Qt 组件（测试组件放到 tests 子目录里再找）
find_package(Qt5 REQUIRED COMPONENTS Core Gui Sql Widgets)

# ============= 子目录 =============
add_subdirectory(src)      # 创建 app_lib (这个源文件，其实就是一个库)


# 直接在根定义主可执行程序（方案B）
add_executable(executable src/main.cpp)


# 总结：PRIVATE = 只在当前目标内部使用，防止使用要求向下游扩散，实现“外部只负责启动、看不见内部”。
target_link_libraries(executable 
    PRIVATE 
        app_lib
)



#测试开关
# if(BUILD_TESTS)
#     enable_testing() # 开启测试项目
#     add_subdirectory(tests) # 添加子目录
# endif()


