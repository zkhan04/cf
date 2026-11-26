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

template <typename TI, typename Func>
  requires invocable<Func, TI>
vector<TI> &map_inplace(vector<TI> &vec, Func f) {
  ll sz = vec.size();
  forn(i, sz) { vec[i] = f(vec[i]); }
  return vec;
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
  int n;
  cin >> n;
  read_vector(char, s, n);

  int ones = 0;
  vector<int> runs;
  int curr_run = 0;

  forn(i, n) {
    if (s[i] == '0') {
      curr_run++;
    } else {
      ones++;
      curr_run -= 1;
      runs.push_back(curr_run);
      curr_run = 0;
      i++;
    }
  }

  runs.push_back(curr_run);

  // 0 -> 1 1
  // 00 -> 10 1
  // 000 -> 010 1
  // 0000 -> 1001 2
  // 00000 -> 10010 2
  // 000000 -> 010010 2
  // 0000000 -> 0100101 3
  // 00000000 -> 01001001  3
  // 000000000 -> 010010010 3
  // 0000000000 -> 0100100101 4
  // 00000000000 -> 01001001001 4
  // 000000000000 -> 010010010010 4

  // swap (a, b, c)
  // if a and c cannot be swapped directly, but b can be sweapped with both?
  // (a,c,b)
  // (b,c,a)
  // (c,b,a)

  auto f = [](int run) -> int { return (run + 2) / 3; };

  int ans = ones + sum(map_inplace(runs, f));

  cout << ans << endl;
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
