#include <boost/asio.hpp>
#include <fmt/core.h>

class TcpConnection {
public:
  TcpConnection(boost::asio::ip::tcp::socket socket)
      : socket_(std::move(socket)),
        buffer_(fmt::format("Hello, I'm {}:{}",
                            socket_.remote_endpoint().address().to_string(),
                            socket_.remote_endpoint().port())) {}

  void on_close(std::function<void()> on_close) { on_close_ = on_close; }

  void start() {
    fmt::println("Sending message to {}:{}",
                 socket_.remote_endpoint().address().to_string(),
                 socket_.remote_endpoint().port());
    boost::asio::async_write(
        socket_, boost::asio::buffer(buffer_),
        [=](const boost::system::error_code &error, size_t bytes_transferred) {
          fmt::println("Sent {} bytes, message=<{}>", bytes_transferred,
                       std::string(buffer_.data(), bytes_transferred));
          socket_.close();
          on_close_();
        });
  }

private:
  boost::asio::ip::tcp::socket socket_;
  std::string buffer_;
  std::function<void()> on_close_;
};

class AsyncTcpServer {
public:
  AsyncTcpServer(boost::asio::io_context &io_context)
      : io_context_(io_context),
        acceptor_(io_context, boost::asio::ip::tcp::endpoint(
                                  boost::asio::ip::tcp::v4(), 12345)) {
    start_accept();
  }

  void start_accept() {
    fmt::println("Accepting connection");
    auto socket = std::make_shared<boost::asio::ip::tcp::socket>(io_context_);
    acceptor_.async_accept(*socket,
                           std::bind(&AsyncTcpServer::handle_accept, this,
                                     socket, std::placeholders::_1));
  };

  void handle_accept(std::shared_ptr<boost::asio::ip::tcp::socket> socket,
                     const boost::system::error_code &error) {
    if (error) {
      fmt::println("Error accepting connection: {}", error.message());
      return;
    }
    fmt::println("Accepted connection from {}:{}",
                 socket->remote_endpoint().address().to_string(),
                 socket->remote_endpoint().port());
    fmt::println("Making TcpConnection");
    auto connection = std::make_shared<TcpConnection>(std::move(*socket));
    connections_.push_back(connection);
    connection->on_close([=]() {
      connections_.erase(
          std::remove(connections_.begin(), connections_.end(), connection),
          connections_.end());
    });
    connection->start();
    start_accept();
  }

private:
  boost::asio::io_context &io_context_;
  boost::asio::ip::tcp::acceptor acceptor_;
  std::vector<std::shared_ptr<TcpConnection>> connections_;
};

int main() {
  boost::asio::io_context io_context;
  AsyncTcpServer server(io_context);
  io_context.run();
  return 0;
}