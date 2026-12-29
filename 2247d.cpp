#include <algorithm>
#include <climits>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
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

// minheap and maxheap so i dont get tripped up by default pqueue behavior again
// :/
template <typename T> using min_heap = priority_queue<T, vector<T>, greater<T>>;

template <typename T> using max_heap = priority_queue<T, vector<T>, less<T>>;

// HIGHER ORDER FUNCTIONS
template <typename TI, typename TO, typename Func>
  requires invocable<Func, TI> && same_as<invoke_result_t<Func, TI>, TO>
vector<TO> map_vec(const vector<TI> &vec, Func f) {
  ll sz = vec.size();
  vector<TO> vec_out(sz);
  forn(i, sz) { vec_out[i] = f(vec[i]); }

  return vec_out;
}

template <typename TI, typename Func>
  requires invocable<Func, TI> && same_as<invoke_result_t<Func, TI>, TI>
void map_vec_inplace(vector<TI> &vec, Func f) {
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

int bit(int p) { return 1ll << p; }

void solve() {
  // how can we minimize k in this scenario?
  // I believe: we can find a method of sorting where k is the length of the
  // whole array - 1 no, we can even do better? let's see...

  int n, q;
  cin >> n >> q;

  read_vector(int, a, n);

  vi ac(a);

  sort_vector(ac);

  int ans = 0;

  for (int i = n - 1; i >= 0; i--) {
    if (ac[i] != a[i]) {
      ans = i;
      break;
    }
  }

  cout << ans << endl;
}

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
