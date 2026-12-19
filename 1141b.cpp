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

int exp(int x, int n) {
  int res = 1;

  for (int i = 0; i < n; i++) {
    res *= x;
  }

  return res;
}

pair<vector<int>, unordered_map<int, int>> factor(int n) {
  int i = 2;
  unordered_map<int, int> f;
  vector<int> fv;
  while (i * i <= n) {
    if (n % i == 0) {
      if (f.contains(i)) {
        f[i]++;
      } else {
        fv.push_back(i);
        f[i] = 1;
      }
      n /= i;
    } else {
      i++;
    }
  }

  if (n != 1) {

    if (f.contains(n)) {
      f[n]++;
    } else {
      f[n] = 1;
      fv.push_back(n);
    }
  }

  sort(fv.begin(), fv.end());

  return {fv, f};
}

void solve() {
  int a, b;
  cin >> a >> b;

  unordered_map<int, int> fa, fb;
  vector<int> fva, fvb;

  auto pa = factor(a);
  auto pb = factor(b);

  fva = pa.first;
  fa = pa.second;
  fvb = pb.first;
  fb = pb.second;

  int mn = 1000000001;
  for (auto &factor : fva) {
    if (!fb.contains(factor)) {
      mn = min(mn, factor);
    } else {
      if (fa[factor] > fb[factor]) {
        mn = min(mn, exp(factor, fb[factor] + 1));
      }
    }
  }

  for (auto &factor : fvb) {
    if (!fa.contains(factor)) {
      mn = min(mn, factor);
    } else {
      if (fb[factor] > fa[factor]) {
        mn = min(mn, exp(factor, fa[factor] + 1));
      }
    }
  }

  mn = (mn == 1000000001 ? -1 : mn);

  cout << mn << endl;

  // find the smallest c such that gcd(a,c) is not gcd(b, c).
  // a) find gcd(a,b) = g
  // b) we know that gcd(a, g) = g and gcd(b, g) = g

  // what can we get from just repeatedly modding?
  // in the case of (12, 24) -> not really useful, we jknow that the gcd is 12
  // but it doesn't help us find c = 8 12, 30 -> we get 6. Does the answer have
  // to be a multiple of 6? No, it's 5... Can we cap the answer at the gcd of
  // the two numbers? NO
  //
}

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
