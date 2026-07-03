#include <print>
#include <vector>
#include <chrono>

struct particle
{
  float x, y, z;
  int life;

  void update() { ++life; }
};

void
run()
{
  std::vector<particle*> vec;
  vec.reserve(10000);

  auto start = std::chrono::high_resolution_clock::now();

  for (size_t i{ 0 }; i < 10000; ++i) {
    particle* p = new particle{ 0, 0, 0, 0 };
    vec.push_back(p);
  }

  for (auto* p : vec) {
    delete p;
  }

  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
    std::chrono::duration_cast<std::chrono::microseconds>(end - start);

  std::println("new/delete takes {}", duration);
}

int
main()
{

  for (size_t i{ 0 }; i < 10; ++i) {
    std::print("{}: ", i);
    run();
  }
  return 0;
}
