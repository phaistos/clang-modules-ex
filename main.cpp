import std;
import add;

namespace views = std::ranges::views;

int main() {
  std::vector<int> x { 10, 20, 30 };
  auto x_prime = x | views::transform([](auto x) { return x * 3.14; });
  std::println("{}", x);
  std::println("{}", x_prime);
  std::println("{}", add::add(10, 20));
}
