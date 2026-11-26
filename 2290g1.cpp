#include <algorithm>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <vector>
#include <queue>
#include <cmath>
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
    forn(i, sz) {mx = max(vec[i], mx)};
    return mx;
}

template <typename T>
requires std::integral<T>
T min_vector(vector<T> &vec) {
    ll sz = vec.size();
    ll mn = std::numeric_limits<long long>::max();
    forn(i, sz) {mn = min(vec[i], mn)};
    return mn;
}

template <typename TI> void print_vec(vector<TI> &vec) {
  ll sz = vec.size();
  forn(i, sz) {
      cout << vec[i] << " ";
  }
  cout << endl;
}

void solve() {
  int n, k; cin >> n >> k;

  // steepness, i (where steepness is the absolute difference of v[i], v[i+1])
  // but there is an issue, we actually have to take out TWO entries every time.
  // Or, do we? What if each entry in the pqueue contained a "snapshot" of v[i] and v[i+1] every time we read
  // from it, so we would know if it's a stale entry or not? 
  // there are only at most k stale entries, so this isn't too bad...
  // or actually, just checking that the steepness is accurate is good enough. If it's accurate, then we do want to act on it,
  // even if the heights aren't the same.
  priority_queue<pair<int, int>> steep;

  for(int i = 0; i < n-1; i++) {
    steep.push(i, abs(v[i] - v[i+1]);
  }

  steep.push(n-1, abs(v[n-1] - v[0]));

  read_vector(int, v, n);

  // what could a naive approach look like...
  // maintain a heap of the highest steepness sections
  // keep chipping away at them
  // I think this should be like O(n + klogn) time?

  // remember that it said the min steepness with *at most* k units of soil.
  // okay, so we just peek before placing each unit of soil, right? and keep track of the min
  // oof, k can be as much as 10^18. definitely don't want to iterate over all that.
  // if we place soil on EVERY unit, then we have gone overboard b/c we could get the same steepness with one less unit of soil on each one
  // hard cutoff once we have placed a unit of soil on every unit
  // hmm but in a really evil configuration like:
  // 10^9 [a bunch of zeros] it would take 10^12 operations to complete. Holy moly!
  // How about always trying to keep the top *two* steepnesses on hand? 

  int min_max_steepness = ;

  for(int i = 0; i < k; i++) {
    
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
