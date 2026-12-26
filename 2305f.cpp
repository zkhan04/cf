#include <algorithm>
#include <climits>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <type_traits>
#include <unordered_map>
#include <vector>
using namespace std;

// CONCEPTS
template <typename T>
concept Addable = requires(T a) { a + a; };

// OPERATORS
template <Addable T> T add(T a, T b) { return a + b; }

// CONSTANTS

const int e97 = 1000000007;

// MACROS
#define ll long long
#define int ll
#define pb push_back
#define vi vector<int>
#define sort_vector(v) sort(v.begin(), v.end())
#define YES cout << "yes" << endl
#define NO cout << "no" << endl
#define ALICE cout << "Alice" << endl
#define BOB cout << "Bob" << endl
#define forn(x, n) for (int x = 0; x < n; x++)
#define read_vector(T, name, n)                                                \
  vector<T> name;                                                              \
  forn(i, n) {                                                                 \
    T ai;                                                                      \
    cin >> ai;                                                                 \
    name.push_back(ai);                                                        \
  }

#define read_graph(name, n, DIRECTED)                                          \
  vector<vector<int>> name;                                                    \
  forn(i, n) {                                                                 \
    int u, v;                                                                  \
    cin >> u >> v;                                                             \
    name[u - 1].push_back(v - 1);                                              \
    if (!(DIRECTED))                                                           \
      name[v - 1].push_back(u - 1);                                            \
  }

#define read_ugraph(name, n) read_graph(name, n, false)
#define read_dgraph(name, n) read_graph(name, n, true)

// HIGHER ORDER FUNCTIONS
template <typename TI, typename TO, typename Func>
  requires invocable<Func, TI> && same_as<invoke_result_t<Func, TI>, TO>
vector<TO> map(const vector<TI> &vec, Func f) {
  ll sz = vec.size();
  vector<TO> vec_out(sz);
  forn(i, sz) { vec_out[i] = f(vec[i]); }

  return vec_out;
}

template <typename TI, typename Func>
  requires invocable<Func, TI> && same_as<invoke_result_t<Func, TI>, TI>
void map_inplace(vector<TI> &vec, Func f) {
  ll sz = vec.size();
  forn(i, sz) { vec[i] = f(vec[i]); }
}

template <typename TI, typename Func>
  requires invocable<Func, TI, TI> && same_as<invoke_result_t<Func, TI, TI>, TI>
TI reduce(vector<TI> &vec, Func f) {
  ll sz = vec.size();
  TI result = vec[0];
  for (int i = 1; i < sz; i++) {
    result = f(result, vec[i]);
  }
  return result;
}

template <Addable T> T sum_vector(vector<T> &vec) {
  return reduce(vec, add<T>);
}

template <typename T>
  requires std::integral<T>
T max_vector(vector<T> &vec) {
  ll sz = vec.size();
  ll mx = std::numeric_limits<long long>::min();
  forn(i, sz) { mx = max(vec[i], mx); };
  return mx;
}

template <typename T>
  requires std::integral<T>
T min_vector(vector<T> &vec) {
  ll sz = vec.size();
  ll mn = std::numeric_limits<long long>::max();
  forn(i, sz) { mn = min(vec[i], mn); };
  return mn;
}

template <typename TI> void print_vec(vector<TI> &vec) {
  ll sz = vec.size();
  forn(i, sz) { cout << vec[i] << " "; }
  cout << endl;
}

int exp(int x, int n, int mod) {
  int bp = x;
  int res = 1;
  while (n > 0) {
    if (n & 1)
      res = (res * bp) % mod;
    n >>= 1;
    bp = (bp * bp) % mod;
  }

  return res;
}

void solve() {

  // when procesing each one:
  // either: start a new group (set min = a[i])
  // OR: append to a group, keep min the same, only possible if... that group's
  // min is less. But... starting a new is still fine.
  //
  // 3 5 2 2 8 1
  //
  // 3 -> ans = 0, no group of 3 possible
  // 3 5 -> same
  // 3 5 2 -> we can complete a group of 3 on the left, and a group of 2 on the
  // right.

  // is it ever advantageous to do a 3 instead of a 2 or 1?
  // x x x x x 3 1 7
  // 1 1 3 1 7
  // No. in general, we should fill from smallest to largest...
  //
  // 3 5 2 2 8 1
  // 3 5 2 2 8 [1]
  // next: 3 [5 2] [2 8] [1]
  //
  // We know that if there are ANY free windows where we can make a group of
  // size n, there are no smaller numbers within that window... sweep from left
  // to right, try to complete the smallest group possible. there are two
  // possibilities: a) we complete a group that was already started 3 5 2 ->
  // complete either [3 5 2] or [5 2] doesn't matter next: 2 8 1 -> set: r = 5
  // (index of 8)

  // keep track of: length of current segment, min in current segment
  // whenever length >= min in current segment, increment

  int n;
  cin >> n;
  read_vector(int, a, n);

  int mn = e97;
  int l = 0;
  int res = 0;
  for (int i = 0; i < n; i++) {
    mn = min(mn, a[i]);
    l++;

    if (l >= mn) {
      res++;
      l = 0;
      mn = e97;
    }
  }

  cout << res << endl;
}

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
