#include <algorithm>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <vector>
using namespace std;

// CONCEPTS
template <typename T>
concept Addable = requires (T a) {
    a + a;
};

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

template <typename TI, typename TO>
vector<TO> map(const vector<TI> &vec, function<TO(TI)> f) {
  ll sz = vec.size();
  vector<TO> vec_out(sz);
  forn(i, sz) { vec_out[i] = f(vec[i]); }

  return vec_out;
}

template <typename TI>
void map_inplace(vector<TI> &vec, function<TI(TI)> f) {
  ll sz = vec.size();
  forn(i, sz) { vec[i] = f(vec[i]); }
}

template <Addable T>
T sum_vector(vector<T> &vec) {
  ll sz = vec.size();
  ll sum = 0;
  forn(i, sz) { sum += vec[i]; }
  return sum;
}

template <typename T>
requires std::integral<T>
T max_vector(vector<T> &vec) {
    ll sz = vec.size();
    ll mx = std::numeric_limits<long long>::min();
    forn(i, sz) {mx = max(vec[i], mx);};
    return mx;
}

template <typename T>
requires std::integral<T>
T min_vector(vector<T> &vec) {
    ll sz = vec.size();
    ll mn = std::numeric_limits<long long>::max();
    forn(i, sz) {mn = min(vec[i], mn);};
    return mn;
}

template <typename TI> void print_vec(vector<TI> &vec) {
  ll sz = vec.size();
  forn(i, sz) {
      cout << vec[i] << " ";
  }
  cout << endl;
}

// Is there ever a scenario where there is only ONE valid coloring?
// No, because we can just switch all red nodes to blue, and vice versa.
// So, the answers are either Brain Melt, 2, or MANY

// When are there zero possible colorings?
// An example: 1 <-> 2   3  If a vertex has no neighbors, then it's impossible.
// Given a graph where a valid coloring is possible, we can throw in a node ANYWHERE and still make a valid graph.
// What is the minimal valid graph? A graph with two connected nodes

// When do we know that there are only two valid colorings?
// If a graph is a line (each node only has two neighbors, besides the "edge" nodes which has 1)
// Or if a graph is a cycle (each node has two neighbors...?)
// Let's look at the cycle more in detail:

// 1 - 2 - 3 - 4 - 5 -> back to 1
// r b r b r
// b r b r b
// b r b b r
// b r r b r this one has many
//
// 1 - 2 either rb or br -> 2 possibilities
// 1 - 2 - 3 either rbr or brb -> 2 possibilities
// 1 - 2 - 3 - 1: rbr, rrb, brr, brb, bbr, rbb -> many possibilities

// what about a 4-line?
// r b b r
// r b r b
// b r r b
// b r b r MANY
//

// so: if the graph contains a 4-line or a 3-cycle, it is automatically many
// but there are graphs that don't contain these that are still MANY. I need to figure out what special trait
// to look for. what could it be, I wonder.
//
// what about: 
// 1 <-> 2 <-> 3
//       ^
//       |
//       4
// 
// the possibilities are: rbrr
// brbb. STILL two possibilities
// what would a graph without a 4-line or a 3-cycle look like?
// How big of a graph can we make without a 4-line or 3-cycle?
// Infinitely big - but it would just have to be a "friendship" graph where all nodes are connected to one.
// What about a graph like: 1<->2 3<->4 well taht would have many colorings
// So the answer is:
// 0 if there is a node with 0 connections
// 2 if it's a friendship graph (n-1 nodes with 1 connection, 1 node with n-1 connections)
// many otherwise
// hmm, but there is an edge case
// in a graph with two nodes connected to each other, they would both be leaves and both be friends
// keeping track of the # of friends is important. Okay well ngl we can keep track of that

void solve() {
  int n, m;
  cin >> n >> m;
  vector<int> c(n);
  for (int i = 0; i < n; i++) {
      c[i] = 0;
  }

  for (int i = 0; i < m; i++) {
    int u, v; cin >> u >> v;
    c[u-1]++;
    c[v-1]++;
  }

  int friend_found = 0;
  int leafs = 0;

  if (n == 2 && c[0] == 1 && c[2] == 1) {
      cout << 2 << endl;
  }

  forn(i, n) {
    if (c[i] == 0) {
        cout << "Brain Melt" << endl;
        return;
    }
    if (c[i] == n-1){
        friend_found++;
    }

    if (c[i] == 1) {
        leafs++;
    }
  }

  if (friend_found == 1 && leafs == n-1) {
      cout << 2 << endl;
      return;
  } else {
      cout << "Many" << endl;
  }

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
