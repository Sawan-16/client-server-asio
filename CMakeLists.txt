cmake_minimum_required(VERSION 3.16)
project(dummyChat)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_definitions(
    _WIN32_WINNT=0x0A00
    ASIO_STANDALONE
)
find_package(Threads REQUIRED)

add_executable(app dummyServer.cpp)
add_executable(client1 dummyclient.cpp)

target_link_libraries(app PRIVATE Threads::Threads)
target_link_libraries(app PRIVATE ws2_32 wsock32)
target_link_libraries(client1 PRIVATE Threads::Threads)
target_link_libraries(client1 PRIVATE ws2_32 wsock32)

