#include <cstdint>
#include <cmath>
#include <fstream>
#include <iostream>
#include <float.h>

const int kNRectangles = 100000;

union FloatUnion {
  float f;
  std::uint32_t u;
};

void uint_to_bin(std::uint32_t n, bool all_bits = false) {
  std::uint32_t bitmask = 1U << (sizeof(std::uint32_t) * 8 - 1);
  if (!all_bits) {
    while (!(n & bitmask)) {
      bitmask >>= 1;
    }
  }

  while (bitmask) {
    std::cout << ((n & bitmask) ? 1 : 0);
    bitmask >>= 1;
  }
  std::cout << '\n';
}

void float_to_bin(float f) {
  FloatUnion u;
  u.f = f;
  uint_to_bin(u.u, true);
}

float numeric_integral(float (*func)(float), float a, float b, int n) {
  float integral = 0.0f;
  float curr = a;
  float step = (b - a) / static_cast<float>(n);
  for (int i = 0; i < n; ++i) {
    integral += func(curr - 0.5f * step) * step;
    curr += step;
  }
  return integral;
}

void task0() {
  std::uint32_t num = 5U;
  uint_to_bin(num);
  std::cout << '\n';
}

void task1() { float_to_bin(3.14f); }

void task2() {
  float f = 10.0f;
  for (int i = 0; i < 12; ++i) {
    std::cout << '\n' << f << '\n';
    float_to_bin(f);
    f *= 10.0f;
  }
}

void task3() {
  float f = 10.0f;
  int cnt = 0;
  while (f < 2e7f) {
    f += 1.0f;
    ++cnt;
    if (cnt % 10000000 == 0)
      std::cout << cnt << '\n';
  }
  std::cout << "finished\n";
}

void task4() {
  for (int i = 0; i < kNRectangles; ++i)
    if (i % 100 == 0)
      std::cout << static_cast<float>(numeric_integral(std::sin, 0.0f, static_cast<float>(M_PI), i)) << '\n';
}

void for_graphs() {
  std::ofstream ofs("data.csv");
  for (int i = -10000; i < 10000; ++i) {
    ofs << static_cast<float>(i) * 0.001f << ", ";
  }
  ofs << "\n";

  for (int i = -10000; i < 10000; ++i) {
    ofs << std::sin(i * 0.001f) << ", ";
  }
  ofs << "\n";

  for (int i = -10000; i < 10000; ++i) {
    ofs << std::cos(i * 0.001f) << ", ";
  }
  ofs << "\n";

  for (int i = -10000; i < 10000; ++i) {
    ofs << -std::cos(i * 0.001f) << ", ";
  }
  ofs << "\n";

  for (int i = 0; i < kNRectangles; ++i) {
    ofs << i << ", ";
  }
  ofs << "\n";

  for (int i = 0; i < kNRectangles; ++i) {
    ofs << numeric_integral(std::sin, 0.0f, static_cast<float>(M_PI), i) << ", ";
  }
  ofs.close();
}

int main() {
  float f = -std::numeric_limits<float>::max(); 
  std::cout << f << '\n';
  float_to_bin(f);


  std::cout << f - 1000 << '\n';
  float_to_bin(f - 1000);

  return 0;

  task0();
  task1();
  task2();
  task4();
  for_graphs();
  /* пункт 3 из лабы я запустил последним т.к там у нас живет бесконечный цикл(это надо по заданию) */
  task3(); 
  return 0;
}
