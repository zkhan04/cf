#include <algorithm>
#include <climits>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <type_traits>
#include <utility>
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

// what are some traits of an alternating closed walk?
// 1) each vertex involved needs to have at least one pink, and one black, edge
// attached to it. if a vertex only has edges of one color connected to it, that
// vertex doesn't even matter. 2) In order for it to be alternating, there needs
// to be an even # of nodes in the walk (including repeating...)

// idea: create a graph where if three nodes a-b-c are connected by a black-pink
// walk in og graph, then a-c are connected in this graph all cycles starting
// with black - are cycles starting with pink in reverse !! if we do this, then
// we can reduce the problem to cycle detection.

// how can we prune the graph first, though?
// if an edge is connected to a node that only has black or pink edges, erase
// the edge

// so, what would happen in the example?
// the graph would look like:
// starting at n=1:
// 1 has black edge to 4 -> search for pink neighbors of 4
// 4's pink neighbors are 5,6 -> (1, 5), (1, 6)
//
// nvm, this can just be literal cycle detection in each connected component
// but based on the depth we alternate between needing a black edge or a pink
// edge also good, because we don't have to ignore the parent when doing this.
// and we need even depth...?

// what would be the correct data structure for this? vector<vector<pair<int,
// int>> would be fine.
void solve() {
  int n, m;
  cin >> n >> m;

  vector<vector<int>> graph(n + 1);
  vector<vector<int>> tgraph(2 * n + 1);
  forn(i, m) {
    int u, v, c;
    cin >> u >> v >> c;

    graph[u].push_back(v);
    graph[v].push_back(u);

    // consider that node u has a black and pink edge attached to it.
    // so, we want both the black edge and the pink edge to be attached when
    // constructing this graph too... black edge outgoing, pink edge incoming?

    if (c == 1) {
      tgraph[u].push_back(v + n);
      tgraph[v].push_back(u + n);
    } else {
      tgraph[u + n].push_back(v);
      tgraph[v + n].push_back(u);
    }
  }

  // what would have made this problem easier to solve? Definitely a DFS helper
  // function.

  // get # of connected components

  // question: do we lose anything by making this a directed graph? I don't
  // think so. Can we prove that, though... A black edge points from g1 to g2, a
  // pink edge points from g2 to g1. but we dont want the graph representation
  // to change depending on what order things are input in. for cycle detection,
  // we need to keep track of the parent node.

  // a good DFS function could be good here. For cycle detection, their DFS does
  // the following: dfs_0 is used for fiding the connected components dfs_1 is
  // used for cycle detection they have three values for used1: 0, 1, 2 I
  // assume: 0 means the node hasn't been explored yet 1 means the node is
  // currently being explored 2 means that the node has been completely DFSed

  // so we're saying that instead, we should have one DFS function that
  // constructs a list of all of the nodes in the component, and then iterate
  // over that with our cycle detection algorithm. makes sense!
  //
  vector<int> visited(n + 1);
  vector<int> comp;
  function<void(int)> build_component = [&](int u) {
    visited[u] = 1;
    comp.push_back(u);
    for (auto &v : graph[u]) {
      if (!visited[v]) {
        build_component(v);
      }
    }
  };

  int result = 0;

  vector<int> explored(2 * n + 1);
  int cycle_found = 0;
  function<int(int)> cycle_detect = [&](int u) -> int {
    explored[u] = 1;
    for (auto &v : tgraph[u]) {
      if (explored[v] == 0) {
        cycle_detect(v);
      } else if (explored[v] == 1) {
        cycle_found = 1;
      }
    }
    explored[u] = 2;
    return 0;
  };

  for (int i = 1; i < n + 1; i++) {
    comp = {};
    cycle_found = 0;
    if (visited[i])
      continue;
    build_component(i);
    for (auto &u : comp) {
      if (!explored[u])
        cycle_detect(u);
    }
    result += cycle_found;
  }

  cout << result << endl;
}

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
