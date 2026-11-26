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

template <typename T> int count_unique_with_set(vector<T> &vec) {
    
}

void solve() {
  int n; cin >> n;

  read_vector(int, heights, n);

  sort(heights.begin(), heights.end());
  vector<int> out;
  out.resize(n);


  int curr = 0;
  int l = 0;
  int r = n-1;
  int out_count = 0;


  for (int i = 0; i < n; i++) {
    if (heights[i] != curr) {
        out[l] = heights[i];
        l++;
        out_count++;
    } else {
        out[r] = heights[i];
        r--;
        if (i < 2 || heights[i] != heights[i-2]) {
            out_count++;
        }
    }
    curr = heights[i];
  }

  cout << out_count << endl;
  for (int i = 0; i < n; i++) {
      cout << out[i] << ' ';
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
