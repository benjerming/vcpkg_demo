#include <format>
#include <print>
#include <string>

int main() {
  // std::string - 编码不明确
  std::string str = "Hello 世界"; // 编码取决于源文件编码

  // std::u8string - 明确UTF-8编码
  std::u8string u8str = u8"Hello 世界"; // 保证是UTF-8

  // 输出长度差异
  std::println("std::string length: {}", str.length());     // 12
  std::println("std::u8string length: {}", u8str.length()); // 12

  return 0;
}