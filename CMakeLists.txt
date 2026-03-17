cmake_minimum_required(VERSION 3.22)
set(CMAKE_CXX_STANDARD 17)

find_package(ASIO REQUIRED)
find_package(LUAJIT REQUIRED)
find_package(RAYLIB REQUIRED)
find_package(GTest REQUIRED)

add_executable(example example.cpp)
target_link_libraries(example asio::asio ws2_32 mswsock)

add_executable(lua lua.cpp)
target_link_libraries(lua asio::asio ws2_32 mswsock)
target_link_libraries(lua LuaJIT::LuaJIT)
target_link_libraries(lua Raylib::Raylib)

enable_testing()
add_executable(test_t test.cpp)
target_link_libraries(test_t asio::asio)
target_link_libraries(test_t GTest::GTest)
add_test(NAME one COMMAND test_t)