cmake_minimum_required(VERSION 3.10)

project(Asio)

find_package(fmt CONFIG REQUIRED)
find_package(Boost CONFIG REQUIRED COMPONENTS asio)

add_executable(asio asio.cpp)
target_link_libraries(asio PRIVATE fmt::fmt Boost::asio)
