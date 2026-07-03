#include <print>
#include <vector>
#include "MemoryPoolib.h"
#include <chrono>

struct particle
{
  float x, y, z;
  int life;

  static void* operator new(size_t n);
  static void operator delete(void* p) noexcept;
  void update() { ++life; }
};

static FixedSizePool g_particlePool(sizeof(particle));

void*
particle::operator new(size_t n)
{
  return g_particlePool.allocate();
};

void
particle::operator delete(void* p) noexcept
{
  g_particlePool.deallocate(p);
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

  std::println("BlockSize = {}\tBlockPerPage = {}\tnew/delete need {}",
               g_particlePool.getBlockSize(),
               g_particlePool.getBlocksPerPage(),
               duration);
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