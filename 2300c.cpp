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
#define forn(x, n) for (int x = 1; x <= n; x++)
#define read_vector(T, name, n)                                                \
  vector<T> name(n + 1);                                                       \
  forn(i, n) {                                                                 \
    T ai;                                                                      \
    cin >> ai;                                                                 \
    name[i] = ai;                                                              \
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

int logb(int x) {
  for (int i = 60; i >= 0; i--) {
    if ((x & bit(i)) > 0) {
      return i;
    }
  }

  return -1;
}

int within(int l, int x, int r) {
  return (l <= x & x <= r) || (r <= x && x <= l);
}

void update_segtree(vi segtree, vi a, int i, int v,
                    const function<int(int, int)> &f) {
  a[i] = v;
  int en = bit(logb(a.size()));

  segtree[i + 2 * en] =
}

void solve() {
  int n, q;
  cin >> n >> q;
  read_vector(int, a, n);

  // what things do we have in a segment tree?
  // first of all - we need to size our segment tree to (4 * n + 1 :D)
  //
  //

  int en = bit(logb(x));

  vi mn_tree(4 * en + 1);
  vi mx_tree(4 * en + 1);

  // populate the bottom level of the segtree

  forn(i, n - 1) {
    int i2 = i + 2 * en;
    mn_tree[i2] = min(a[i], a[i + 1]);
    mx_tree[i2] = max(a[i], a[i + 1]);
  }

  for (int i = n; i <= 2 * en; i++) {
    int i2 = i + 2 * en;
    mn_tree[i2] = e97;
    mx_tree[i2] = -e97;
  }
}

void solve2() {
  int n, q;
  cin >> n >> q;
  read_vector(int, a, n);

  // map of maps?
  // EITHER:
  // * binary search for closest # on the left, sort by largest on the right
  // * binary search for closest # on the right, sort by largest on the left
  // What is the disadvantage? Neither of these might actually work...
  //
  // on the other hand, we could keep track of segments or something...
  // think of it this way: at a certain index, we can do anything with:
  // what about: keeping track of min/max across each subtree so we know where
  // to go... and repeatedly doing this until we find our indices?

  // 1 2 3 4 5 -> 5 thingimabobbers
  // 5 -> we keep a 4, 1 underneath, so:
  // how do we calculate the segtree index a priori?
  //
  //
  // 7 -> we need segtree of 8 -> (4, 4) -> (2, 2, 2, 1)?
  // we can just fill in dummy values lol
  //

  int en = bit(logb(n - 1));
  vi mn_tree(4 * en);
  vi mx_tree(4 * en);

  auto update_parent_node = [&mn_tree, &mx_tree](this auto &&self,
                                                 int i) -> void {
    // cout << "update parent node " << i << endl;

    int p = (i - 1) / 2;

    mn_tree[p] = min(mn_tree[2 * p + 1], mn_tree[2 * p + 2]);
    mx_tree[p] = max(mx_tree[2 * p + 1], mx_tree[2 * p + 2]);

    if (p != 0)
      self(p);
  };

  auto insert_leaf_node = [&a, &en, &mn_tree, &mx_tree, &n,
                           &update_parent_node](int i, int v) -> void {
    if (i < n)
      a[i] = v;
    int k = i + 2 * en;
    if (i < n - 1) {
      mn_tree[k] = min(a[i], a[i + 1]);
      mx_tree[k] = max(a[i], a[i + 1]);
    } else {
      mn_tree[k] = e97;
      mx_tree[k] = -e97;
    }

    update_parent_node(k);
  };

  for (int i = 0; i < 2 * en; i++) {
    insert_leaf_node(i, (i < n) ? a[i] : 0);
  }

  for (int i = 0; i < q; i++) {
    int type;
    cin >> type;
    if (type == 1) {
      int p, v;
      cin >> p >> v;

      insert_leaf_node(p - 1, v);
      if (p >= 2) {
        insert_leaf_node(p - 2, a[p - 2]);
      }
    } else {
      int x;
      cin >> x;
      int idx = 0;
      while (idx < 4 * en) {
        // cout << idx << endl;
        if (idx >= 2 * en) {
          int ai = idx - 2 * en;
          cout << a[ai] << ' ' << x << ' ' << a[ai + 1] << endl;
          if (within(a[ai], x, a[ai + 1])) {
            cout << ai + 1 << endl;
            break;
          }
        }

        if (!(within(mn_tree[idx], x, mx_tree[idx]))) {
          // cout << mn_tree[idx] << ' ' << x << ' ' << mx_tree[idx];
          cout << -1 << endl;
          break;
        }

        int left = 2 * (idx + 1) - 1;
        int right = 2 * (idx + 1);

        if (within(mn_tree[left], x, mx_tree[left])) {
          idx = left;
        } else {
          idx = right;
        }
      }
    }
  }
}

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    cout << "test " << i << endl;
    solve();
  }

  return 0;
}
