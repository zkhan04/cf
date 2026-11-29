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

// what do we know right now?
// Each comparison costs k, so if we choose n then there is a resonance cost of
// k * (n-1).
//
// Ideal answer with n = 2: take the largest and smallest elemente.
// Ideal answer with n = 4? for example: 1 2 3 4
// we could do: 1,2 3,4 in order to get diffs of: 1,1,2
// or: 1,3 2,4 to get: 2,2,1
// or: 1,4,2,3 to get: 3,1,1
//
// My intuition is telling me that this could have something to do with a
// heap/tree? Where a node's parent is the one it lost to, and its children are
// the nodes that it beat. This would fulfill the properties of a max heap for
// sure. The LARGEST node should kill as many little nodes as possible, so: 4
// should go against 2 and 1 - but I don't see how that's possible. Why? If 4
// beats 1 in the first round, then 2 must face off against 3 If 2 moves on the
// second round, it can only be because it beat #1. Moral of the story? In order
// to get to the 2nd round, must at least be the 3rd best photo.
//
// 1 2 3 4
//
// 4's second opponent must be at least the
//
// Let's look at: 1 2 3 4 5
// For 5 to kill 3, 1: 5 1 3 2 -> 5 3 -> 5
//
// 8's
//
// 1 2 3 4 5 6 7 8
// I'm going to assume that maximizing the resonance on lower levels
// is always better than maximizing on higher levels.
//
// What invariants are there in the question?
// 1 2 3 4 5 6 7 8
//
// 1 5 2 6 3 7 4 8
//
// Then we arrange those pairs:
//
// 1 5 3 7 2 6 4 8
//
// 4+4+4+4+2+2+1 :) = 21 (gained 8)
//
// And what if we only did four in this case?
//
// 1 7 2 8
// 6 + 6 + 1 = 13
// 1 5 3 7
// 4 + 4 + 2 = 10
//
int diff(vector<int> v) {
  int result = 0;
  if (v.size() < 2)
    return result;
  vector<int> v2;
  for (int i = 0; i < v.size() / 2; i++) {
    result += v[i + v.size() / 2] - v[i];
    v2.push_back(v[i + v.size() / 2]);
  }

  return result + diff(v2);
}

void solve() {
  int m, k;
  cin >> m >> k;

  read_vector(int, p, m);

  sort_vector(p);

  int max_res = 0;
  for (int n = 2; n <= m; n *= 2) {
    vector<int> v;
    int res;
    for (int i = 0; i < n / 2; i++) {
      v.push_back(p[i]);
    }

    for (int i = m - n / 2; i < m; i++) {
      v.push_back(p[i]);
    }

    res = diff(v);

    res -= k * (n - 1);

    max_res = max(res, max_res);
  }

  cout << max_res << endl;
}

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
