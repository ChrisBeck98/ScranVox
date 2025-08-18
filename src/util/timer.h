#pragma once
#include <chrono>

struct Timer {
  using clock = std::chrono::high_resolution_clock;
  clock::time_point t0 = clock::now();
  void reset() { t0 = clock::now(); }
  double elapsed() const {
    using namespace std::chrono;
    return duration<double>(clock::now() - t0).count();
  }
};