#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>


void check_sort(void (*func)(int *, int), int *a, int *b, int n);

class Heap {
 public:
  Heap();

  std::size_t len() const { return arr_.size() > 1 ? arr_.size() - 1 : 0; }

  void sift_up(std::size_t i);
  void sift_down(std::size_t i);
  void Insert(int key);
  void ExtractMax();
  int GetMax() const;

 private:
  std::vector<int> arr_;
};

Heap::Heap() { arr_.push_back(0); }

void Heap::sift_up(std::size_t i) {
  if (i == 0) {
    return;
  }
  std::size_t parent = i / 2;
  if (parent == 0) {
    return;
  }
  if (arr_[i] > arr_[parent]) {
    std::swap(arr_[i], arr_[parent]);
    sift_up(parent);
  }
}

void Heap::sift_down(std::size_t i) {
  std::size_t n = arr_.size();
  std::size_t l = 2 * i;
  std::size_t r = 2 * i + 1;
  std::size_t big = i;

  if (l < n && arr_[l] > arr_[big])
    big = l;
  if (r < n && arr_[r] > arr_[big])
    big = r;

  if (big != i) {
    std::swap(arr_[i], arr_[big]);
    sift_down(big);
  }
}

void Heap::Insert(int key) {
  arr_.push_back(key);
  sift_up(arr_.size() - 1);
}

void Heap::ExtractMax() {
  if (arr_.size() <= 1)
    return;

  arr_[1] = arr_.back();
  arr_.pop_back();

  if (arr_.size() > 1)
    sift_down(1);
}

int Heap::GetMax() const { return arr_[1]; }

void check_sort(void (*func)(int *, int), int *a, int *b, int n) {
  std::ofstream f("results.csv", std::ios::out | std::ios::app);

  for (int k = 1; k <= n; ++k) {
    for (int i = 0; i < k; ++i) {
      a[i] = b[i];
    }

    auto start = std::chrono::high_resolution_clock::now();
    func(a, k);
    auto end = std::chrono::high_resolution_clock::now();

    auto nsec = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
    f << nsec << ' ';
  }
  f << '\n';
}

void bubble_sort(int *a, int n) {
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n - i - 1; ++j) {
      if (a[j] > a[j + 1]) {
        int tmp = a[j];
        a[j] = a[j + 1];
        a[j + 1] = tmp;
      }
    }
  }
}

void insertion_sort(int *a, int n) {
  for (int i = 1; i < n; ++i) {
    int j = i - 1;
    while (j >= 0 && a[j] > a[j + 1]) {
      int tmp = a[j];
      a[j] = a[j + 1];
      a[j + 1] = tmp;
      --j;
    }
  }
}

void choice_sort(int *a, int n) {
  for (int i = 0; i < n - 1; ++i) {
    for (int j = i + 1; j < n; ++j) {
      if (a[i] > a[j]) {
        int tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
      }
    }
  }
}

void test_merge_sort(int *a, int n) {
  std::vector<int> res(static_cast<std::size_t>(n));
  merge_sort(a, res.data(), 0, n - 1);
}

void merge_sort(int *a, int *res, int l, int r) {
  if (l >= r)
    return;

  int mid = l + (r - l) / 2;
  merge_sort(a, res, l, mid);
  merge_sort(a, res, mid + 1, r);

  int k = l;
  int i = l;
  int j = mid + 1;

  while (i <= mid && j <= r) {
    if (a[i] <= a[j]) {
      res[k++] = a[i++];
    } else {
      res[k++] = a[j++];
    }
  }

  while (i <= mid) {
    res[k++] = a[i++];
  }
  while (j <= r) {
    res[k++] = a[j++];
  }

  for (int idx = l; idx <= r; ++idx) {
    a[idx] = res[idx];
  }
}

void test_qsort(int *a, int n) { my_qsort(a, 0, n - 1); }

void my_qsort(int *a, int l, int r) {
  if (l >= r)
    return;

  int pivot_index = l + std::rand() % (r - l + 1);
  int pivot = a[pivot_index];

  int i = l;
  int j = r;
  while (i <= j) {
    while (a[i] < pivot)
      ++i;
    while (a[j] > pivot)
      --j;
    if (i <= j) {
      int tmp = a[i];
      a[i] = a[j];
      a[j] = tmp;
      ++i;
      --j;
    }
  }
  if (l < j)
    my_qsort(a, l, j);
  if (i < r)
    my_qsort(a, i, r);
}

void heapsort(int *a, int n) {
  Heap h;
  for (int i = 0; i < n; ++i) {
    h.Insert(a[i]);
  }

  for (int i = n - 1; i >= 0; --i) {
    a[i] = h.GetMax();
    h.ExtractMax();
  }
}
