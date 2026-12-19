#include <algorithm>
#include <climits>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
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

void solve() {
  // how to calculate the diversity of a string?
  // because we can choose to set x to 0 or 1, it
  // toggling ALL characters has no effect.

  // diversity of : 1 0 0 1?
  // if l-r = 0:
  // 0 0 0 1
  // 1 0 0 0
  // 1 0 0 1
  // 1 1 0 1
  // 1 0 1 1
  // 1 0 0 1 -> duplicate
  // l-r = 1:
  // 1 1 0 1 -> duplicate
  // 1 1 1 1
  // 1 0 1 1 -> duplicate
  // l - r = 3:
  // 1 1 1 1 -> duplicate
  // 1 1 1 1 -> duplicate
  // diversity of 4... ouch
  //
  // 1 1 1 1 1+4+3+2+1
  // 0 1 1 1
  // 1 0 1 1
  // 1 1 0 1
  // 1 1 1 0
  // 0 0 1 1
  // 1 0 0 1
  // 1 1 0 0
  // 0 0 0 1
  // 1 0 0 0
  // 0 0 0 0
  //
  // so, where do duplicates come from?
  // 00:
  // 10, 01, 11 can be constructed
  // we want to be as close as possible to an all 1s or all 0s string.
  // if we need to accept a certain amount of 0s... where do we want them?
  // let's look at the strings 1100 vs. 1001
  //
  // 1100:
  //
  // 0100, 1000, 1110, 1101
  // 0000, 1110, 1000, 1111 -> 1110 and 1000 are duplicates
  // conjecture time!! If there is something like 111000, then:
  // Everything after 4 is a duplicate. Why?
  // Because the effects of one of those operations could be done by either a
  // 3-op or a 1-op. If there is 10, then impossible for 2 to have an effect.
  // How can we quantify this?
  // 10 -> 1 (0 op) + 2 (1 op) + 1 (2 op) - 1 (1 of length 1, 0 of length 1)
  // 100 -> 1 (0 op) + 3 (1 op) + 2 (2 op) - 1 (1 of length 1, 0 of length 2) +
  // 1 (3 op) - 1 (3 op) So: 1111 we do 1 + 2 + 3 + 4 1 0 0 1: we do (1) + 1 + 1
  // + 2 + 1 Or: for each segment of length k: k * (k + 1) / 2 We want to
  // maximize segment lengths such that the sum of k * (k + 1)  / 2 is
  // maximized. How? If we have to choose between 6-4 vs. 5-5: 21 + 10 vs. 15 +
  // 15
  //
  // What did the answer look like for: 1101001?
  // 1111101 -> 15 + 1 + 1 + 1 = 18
  // 1100000 -> 3 + 15 + 1 = 19
  // 0001001 -> 6 + 1 + 3 + 1 + 1 = 12?
  //
  // Well, keep this in mind: The # of places where anoperation has an impact,
  // is actually the # of places where s[i] and s[i + x] are equivalent! An
  // O(n^2) solution will TLE, but it could still help to think of the O(n^2)
  // solution first. For 1 1 1 1, it may look like: 1 1 1 1 1 1 1 1 1
  // 1
  //
  // for 1 0 0 1:
  // 1 0 0 1
  // 1 1 0
  // 1 0
  // 1 -> the diversity is 7
  // Oof, so now look:
  // It is permutation-invariant
  // for 1 0 1 0:
  // 1 0 1 0
  // 1 0 1
  // 1 0
  // 1
  //
  // so: 0 0 1 0
  //     0 0 0 0
  //     1 1 1 0
  //     1 1 1 1
  //     1 0 0 0
  //     1 0 1 1
  //     1 0 1 0
  //     BINGO! So it doesn't matter where we put the odd elements out.
  //
  //
  //
  //
  //
  int n, k;
  cin >> n >> k;

  int o = 0;
  int z = 0;

  for (int i = 0; i < n; i++) {
    char c;
    cin >> c;
    (c == '0') ? z++ : o++;
  }

  if (z <= o) {
    z = max(0ll, z - k);
    o = min(n, o + k);
  } else {
    o = max(0ll, o - k);
    z = min(n, z + k);
  }

  int res = (o * (o + 1) + z * (z + 1)) / 2 + 1;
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
