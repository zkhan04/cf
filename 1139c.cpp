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

void solve() {
  int n;
  cin >> n;
  read_vector(int, a, n);

  vector<int> cumsum(n);
  unordered_map<int, int> freq;

  int sm = sum_vector(a);

  cumsum[0] = a[0];
  cumsum[1] = a[0] + a[1];
  int cs = cumsum[1];

  int res = 0;

  for (int i = 2; i < n; i++) {
    cs += a[i];
    int rsum = sm - cs;
    cumsum[i] = cs;
    if (rsum == -1 && sm == -1) {
      res += (rsum - 1);
    } else {
      int tgt = (sm - rsum) / (rsum + 1);
      if ((sm - rsum) % (rsum + 1) == 0) {
        if (freq.contains(tgt))
          res += freq[tgt];
      }
    }
    freq[cs]++;
  }

  // the sum of the right subarray is sum - prefix sum of the first 2 (i - 1)

  for (int i = 2; i < n; i++) {
  }

  // can we do this with two pointers?
  // I don't think the nature of this is like trapping rain water. Hmm. What
  // about with dynamic programming? Specifically, given that we have the answer
  // for the first n elements, can we get the answer for the first n+1 elements
  // in O(1) time? let's look at : 2 1 5 1 2 the answer for 2 1 5 is 0 2 1 5 1
  // is also 0 2 1 5 1 2 is 2 - either [1,5] or [5,1] are valid subarrays.
  // Whenever we add a new element, a new LEFT subarray is possible and a new
  // RIGHT subarray is possible. In O(1) time, can we see if that new LEFT
  // subarray results in a valid partition? What info can we store in a DP
  // array? We could store something like: what divisors are we missing to make
  // this possible? i.e. with 2 1 5 - we could mark a 3 in the DP array - but it
  // would have to be unmarked at some point. 2 1 5 1 - a new MIDDLE array is
  // possible: 1,5 and a new LEFT array is possible: 2. 2 1 5 1 2 - new middle
  // array is possible: No, nvm, there are three new possible middle subarrays.
  // Am i retarded?
  // just k me dude how does this already have 3000 solves
  //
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
