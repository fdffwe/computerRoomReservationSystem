# Library target for core application logic

set(APP_LIB_NAME app_lib)

set(PRIVATE_SOURCES
    login.cpp
    myDatabase.cpp
    manager.cpp
    student.cpp
    teacher.cpp
)

set(PUBLIC_HEADERS
    ${PROJECT_SOURCE_DIR}/include/login.h
    ${PROJECT_SOURCE_DIR}/include/iDatabase.h
    ${PROJECT_SOURCE_DIR}/include/myDatabase.h
    ${PROJECT_SOURCE_DIR}/include/manager.h
    ${PROJECT_SOURCE_DIR}/include/student.h
    ${PROJECT_SOURCE_DIR}/include/teacher.h
)

set(UI_FILES
    ${PROJECT_SOURCE_DIR}/resource/ui/login.ui
    ${PROJECT_SOURCE_DIR}/resource/ui/manager.ui
    ${PROJECT_SOURCE_DIR}/resource/ui/addUser.ui
    ${PROJECT_SOURCE_DIR}/resource/ui/addRoom.ui
    ${PROJECT_SOURCE_DIR}/resource/ui/student.ui
    ${PROJECT_SOURCE_DIR}/resource/ui/teacher.ui
    ${PROJECT_SOURCE_DIR}/resource/ui/reservateOrder.ui
)


# “声明并构建库目标 app_lib”，把组成它的源文件/头文件/Qt UI 文件交给 CMake，让后续的 
# target_include_directories、target_link_libraries 等可以针对这个库设置属性
# APP_LIB_NAME 包含下面的所有文件
add_library(${APP_LIB_NAME}
    ${PRIVATE_SOURCES}
    ${PUBLIC_HEADERS}
    ${UI_FILES}
)

# 头文件搜索路径：对下游公开 include 目录；src 只在内部使用
# 这里使用 BUILD_INTERFACE + INSTALL_INTERFACE 为未来安装做准备

# 头文件的包含路径
target_include_directories(${APP_LIB_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# 公开 Qt 依赖（下游链接该库即可获得 Qt 头与链接库）
# 也可改成 PRIVATE 然后在可执行和测试里单独再写一遍

target_link_libraries(${APP_LIB_NAME}
    PUBLIC
        Qt5::Core
        Qt5::Widgets
        Qt5::Gui
        Qt5::Sql
)


# 暂时没有，打包的时候才有用
set_target_properties(${APP_LIB_NAME} PROPERTIES EXPORT_NAME app)


