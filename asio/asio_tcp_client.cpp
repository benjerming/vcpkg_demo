#include <boost/asio.hpp>
#include <fmt/core.h>

int main() {
  const auto address = boost::asio::ip::make_address_v4("127.0.0.1");
  const auto port = 12345;
  try {
    const auto remote_endpoint = boost::asio::ip::tcp::endpoint(address, port);
    boost::asio::io_context io_context;
    boost::asio::ip::tcp::socket socket(io_context);

    fmt::println("Connecting to {}:{}", address.to_string(), port);
    socket.connect(remote_endpoint);
    fmt::println(" Connected");

    char buffer[1024];

    fmt::println("Receiving message");
    const auto received = socket.receive(boost::asio::buffer(buffer, 1024));
    fmt::println(" Received: {}", std::string(buffer, received));

    socket.close();
  } catch (const boost::system::system_error &ec) {
    fmt::println("Exception: {}", ec.what());
    return 1;
  }
  return 0;
}
