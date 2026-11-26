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
  int n, w;
  cin >> n >> w;

  cout << n - (n / w) << endl;

  // return
  return;
}

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
