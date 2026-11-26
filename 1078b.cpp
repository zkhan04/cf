#include <algorithm>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <vector>
using namespace std;

#define ll long long
#define int ll
#define YES cout << "yes" << endl
#define NO cout << "no" << endl
#define forn(x, n) for (int x = 0; x < n; x++)
#define read_vector(T, name, n)                                                \
  vector<T> name;                                                              \
  forn(i, n) {                                                                 \
    T ai;                                                                      \
    cin >> ai;                                                                 \
    name.push_back(ai);                                                        \
  }

template <typename TI, typename TO>
vector<TO> map(vector<TI> &vec, function<TO(TI)> &f) {
  ll sz = vec.size();
  vector<TO> vec_out(sz);
  forn(i, sz) { vec_out[i] = f(vec[i]); }

  return vec_out;
}

template <typename TI> void map_inplace(vector<TI> &vec, function<TI(TI)> &f) {
  ll sz = vec.size();
  forn(i, sz) { vec[i] = f(vec[i]); }
}

template <typename T>
  requires requires(T a, T b) {
    { a + b } -> same_as<T>;
  }
T sum(const std::vector<T> &vec) {
  T result = T{};
  for (const auto &x : vec) {
    result += x;
  }

  return result;
}

template <typename T>
  requires requires(T a, T b) { max(a, b); }
T max(const std::vector<T> &vec) {
  T mx = numeric_limits<T>::lowest();

  for (const auto &x : vec) {
    mx = max(x, mx);
  }

  return max;
}

void solve() {
  int n, x, y;
  cin >> n >> x >> y;

  // return
  return;
}

// 15 17 14 15 12 16
// 21 17 7 15 12 16
// 21 17 0 21 12 16
// 14 17 0 21 12 22
// 7 17 0 21 12 28
// 0 23 0 21 12 28
// 0 29 0 14 12 28
// 0 35 0 7 12 28
// 0 35 0 0 18 28
// 0 35 0 0 42 0
// 0 0 0 0 72 0 ??
//
// so what was the process here? Take from a bank
// which is a multiple of x,
// toss it onto the pile which is closest to becoming a multiple of x
// how do we define this?
// p + n * y = m * x FOR SOME m, n
// p = mx - ny
// where m, n > 0

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
