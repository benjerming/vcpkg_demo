cmake_minimum_required(VERSION 3.10)

project(Asio)

find_package(fmt CONFIG REQUIRED)
find_package(Boost CONFIG REQUIRED COMPONENTS asio)

add_executable(async_tcp_server async_tcp_server.cpp)
target_link_libraries(async_tcp_server PRIVATE fmt::fmt Boost::asio)

add_executable(sync_tcp_server sync_tcp_server.cpp)
target_link_libraries(sync_tcp_server PRIVATE fmt::fmt Boost::asio)

add_executable(sync_tcp_client sync_tcp_client.cpp)
target_link_libraries(sync_tcp_client PRIVATE fmt::fmt Boost::asio)
