#include <algorithm>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <vector>
#include <utility>
using namespace std;

#define ll long long
#define YES cout << "yes" << endl
#define NO cout << "no" << endl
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

template <typename TI> void map_inplace(vector<TI> &vec, function<TI(TI)> &f) {
  ll sz = vec.size();
  forn(i, sz) { vec[i] = f(vec[i]); }
}

int ctoi(char c) {
    return c - 'A';
}


void solve() {
  int n; cin >> n;
 
  read_vector(char, vc, n);
  vector<int> vi = map<char, int>(vc, ctoi);

  vector<pair<int, int>> intervals;

  int n_pairs = (n + 1) / 2;

  for (int i = 0; i < n_pairs; i++) {
      int a = min(vi[i], vi[n-i-1]);
      int b = max(vi[i], vi[n-i-1]);

      pair<int, int> p (a, b);
      intervals.push_back(p);
  }

  sort(intervals.begin(), intervals.end());

  int l = 0;
  int r = 0;
  int total = 0;

  for (int i = 0; i < n_pairs; i++) {
      pair<int, int> curr = intervals[i];

      if (curr.first > r) {
          total += (curr.second - curr.first);
          l = curr.first;
          r = curr.second;
      } else if (curr.second > r) {
          total += (curr.second - r);
          r = curr.second;
      }
  }

  cout << total << endl;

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
