cmake_minimum_required(VERSION 3.10)

project(Asio)

find_package(fmt CONFIG REQUIRED)
find_package(Boost CONFIG REQUIRED COMPONENTS asio)

add_executable(asio_tcp_server asio_tcp_server.cpp)
target_link_libraries(asio_tcp_server PRIVATE fmt::fmt Boost::asio)

add_executable(asio_tcp_client asio_tcp_client.cpp)
target_link_libraries(asio_tcp_client PRIVATE fmt::fmt Boost::asio)
