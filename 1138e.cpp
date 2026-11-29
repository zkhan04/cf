#include <algorithm>
#include <climits>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <type_traits>
#include <vector>
using namespace std;

// CONCEPTS
template <typename T>
concept Addable = requires(T a) { a + a; };

// OPERATORS
template <Addable T> T add(T a, T b) { return a + b; }

// MACROS
#define ll long long
#define int ll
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

void solve() {
  int a, x, k;
  cin >> a >> x >> k;
  int kx = k + 1;

  int l = -1;
  int r = 30 * (k + 1);

  while (r - l > 1) {
    int mid = (l + r) / 2;
    int g = a + mid * x;
    int q = mid / kx;
    int rem = mid % kx;
    int res = (kx - rem) * ((1ll << q) - 1) + rem * ((1ll << (q + 1)) - 1);

    if (res >= g) {
      // this wouldn't work, so the answer must be strictly less than mid.
      r = mid;
    } else {
      // it could work, so we may want to use this value of mid.
      l = mid;
    }
  }

  cout << a + l * x << endl;
}

// 5 1 3 - why is the best possible answer 13 and not 11?
// why can't we solve this in a greedy manner?
// how do we know when it's better to give a compliment early?
// hmm - we know that giving a compliment after n steps without a compliment,
// means that it would take like n steps after that for aubrey to reach
// where she would have reached on the next step. and by then,
// you are like nx steps up the ladder.
// i still am not sure about this, honestly... this is a hard question for sure
// giving compliments early is not the best strategy either
// why did the greedy solution work for 1 10000 100000000?
//

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
