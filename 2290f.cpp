#include <algorithm>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <vector>
using namespace std;

#define ll long long
#define int ll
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
vector<TO> map(vector<TI> &vec, function<TO(TI)> &f) {
  ll sz = vec.size();
  vector<TO> vec_out(sz);
  forn(i, sz) { vec_out[i] = f(vec[i]); }

  return vec_out;
}

template <typename TI> void map_inplace(vector<TI> &vec, function<TI(TI)> &f) {
  ll sz = vec.size();
  forn(i, sz) { vec[i] = f(vec[i]); }
}

void solve() {
  int n; cin >> n;
  read_vector(int, b, n);
  vector<int> f(n);

  int sum = 0;
  for(int i = 0; i < n; i++) {
    sum += b[i];
  }

  if (sum != 0) {
      cout << -1 << endl;
      return;
  }

  for(int i = 0; i < n; i++) {
      f[i] = 0;
  }

  for(int i = 0; i < n; i++) {
      if (i - b[i] < 0 || f[n - i - 1 + b[i]] != 0) {
          cout << -1 << endl;
          return;
      }
      f[n - i - 1 + b[i]] = i+1;
  }

  for (int i = 0; i < n; i++) {
      cout << f[i] << " ";
  }
  cout << endl;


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
