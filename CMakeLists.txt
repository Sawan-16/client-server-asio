cmake_minimum_required(VERSION 3.16)
project(dummyChat)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_definitions(
    _WIN32_WINNT=0x0A00
    ASIO_STANDALONE
)
find_package(Threads REQUIRED)

include(FetchContent)
FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
    GIT_TAG v7.0.3
)
FetchContent_MakeAvailable(ftxui)

add_executable(app dummyServer.cpp)
add_executable(client1 dummyclient.cpp)
add_executable(exp exp.cpp)

target_link_libraries(app PRIVATE Threads::Threads)
target_link_libraries(app PRIVATE ws2_32 wsock32)
target_link_libraries(client1 PRIVATE Threads::Threads)
target_link_libraries(client1 PRIVATE ws2_32 wsock32)
target_link_libraries(exp PRIVATE ftxui::ftxui) 
target_link_libraries(app PRIVATE ftxui::ftxui)
target_link_libraries(client1 PRIVATE ftxui::ftxui) 
target_link_libraries(exp PRIVATE ws2_32 wsock32)
