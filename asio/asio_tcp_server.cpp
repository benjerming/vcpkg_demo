#include <boost/asio.hpp>
#include <boost/asio/ip/address_v4.hpp>
#include <fmt/core.h>

int main() {
  const auto address = boost::asio::ip::make_address_v4("127.0.0.1");
  const auto port = 12345;
  const auto local_endpoint = boost::asio::ip::tcp::endpoint(address, port);
  boost::asio::io_context io_context;
  boost::asio::ip::tcp::acceptor acceptor(io_context, local_endpoint);
  boost::asio::ip::tcp::socket socket(io_context);

  fmt::println("Accepting connection from {}:{}",
               local_endpoint.address().to_string(), local_endpoint.port());
  acceptor.accept(socket);

  const auto remote_endpoint = socket.remote_endpoint();
  fmt::println("Accepted connection from {}:{}",
               remote_endpoint.address().to_string(), remote_endpoint.port());

  char buffer[1024] = "Hello, world!";
  fmt::println("Sending message: {}", buffer);
  socket.send(boost::asio::buffer(buffer, 1024));
  fmt::println(" Sent");

  socket.close();
  return 0;
}
