cmake_minimum_required(VERSION 3.20)
project(Lab7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

add_executable(udp_server UDPServer.cpp)
add_executable(udp_client UDPClient.cpp)
add_executable(tcp_server TCPServer.cpp)
add_executable(tcp_client TCPClient.cpp)

# Подключаем библиотеку Winsock для Windows
foreach(t udp_server udp_client tcp_server tcp_client)
    target_link_libraries(${t} PRIVATE ws2_32)
endforeach()