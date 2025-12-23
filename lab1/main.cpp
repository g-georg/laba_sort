#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>

#include "main.hpp"


int main() {
  std::srand(static_cast<unsigned>(std::time(nullptr)));

  int n = 0;
  if (!(std::cin >> n)) {
    return 1;
  }

  std::vector<int> a(static_cast<std::size_t>(n));
  std::vector<int> b(static_cast<std::size_t>(n));

  for (std::size_t i = 0; i < static_cast<std::size_t>(n); ++i) {
    b[i] = n + 1 - static_cast<int>(i);
  }

  std::ofstream f("results.csv", std::ios::out);

  check_sort(bubble_sort, a.data(), b.data(), n);
  check_sort(insertion_sort, a.data(), b.data(), n);
  check_sort(choice_sort, a.data(), b.data(), n);
  check_sort(test_merge_sort, a.data(), b.data(), n);
  check_sort(test_qsort, a.data(), b.data(), n);
  check_sort(heapsort, a.data(), b.data(), n);

  return 0;
}
