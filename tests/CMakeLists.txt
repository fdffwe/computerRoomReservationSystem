# Tests CMakeLists

find_package(Qt5 REQUIRED COMPONENTS Test)




# 我目前只需要 测试 每一个小模块的东西
set(TEST_SOURCE
    ${PROJECT_SOURCE_DIR}/tests/test_login.cpp
)

set(EXECUTABLE_FILE test_e)


add_executable(${EXECUTABLE_FILE} ${TEST_SOURCE})

target_link_libraries(${EXECUTABLE_FILE} 
    PRIVATE 
        app_lib 
        Qt5::Test
)


add_test(NAME ${EXECUTABLE_FILE} COMMAND ${EXECUTABLE_FILE})
