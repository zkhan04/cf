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

template <typename T>
  requires requires(T a, T b) {
    { a + b } -> same_as<T>;
  }
T sum(const std::vector<T> &vec) {
  T result = T{};
  for (const auto &x : vec) {
    result += x;
  }

  return result;
}

template <typename T>
  requires requires(T a, T b) { max(a, b); }
T max(const std::vector<T> &vec) {
  T mx = numeric_limits<T>::lowest();

  for (const auto &x : vec) {
    mx = max(x, mx);
  }

  return max;
}

void solve() {
  int n;
  read_vector(int, a, n);

  // how to guarantee a win?
  // we win if: the only way Bob can get an array with XOR() of all elements to
  // equal 0, is an array with all 0s. this happens if, after one of Alice's
  // turns:
  //  - a only contains one non-zero -> the XOR of all other elements was less
  //  than a[i] -> XOR(a1...an, a[i]) < a[i]
  //  - a contains all zeros -> the previous a had xor = 0
  // if alice can't make any of these happen on the next turn, then we need to
  // make sure that none of the above are true for the new a :( how?
  //  - anything with two non-zeros that aren't both 1 can force a win
  //  - q: will EVERY array with multiple non-zeros have an i such that XOR(A,
  //  a[i]) < a[i]?
  //  -  if there is only one element that has the unique highest log, then yes
  //  -  if there are two elements with the unique highest log? could be
  // return
  return;
}

// what could alice do with 1 4 5 2 6?
// 001 100 101 010 110
// The XOR of everything besides 4 is 0 - so we could do 1 0 5 2 6 to force 0 4
// 0 0 0 Meaning that the XOR of everything comes out to 4 find two elements
// a[i], a[j] such that XOR (a1...an, a[i], a[j], a[i]-1, a[j]-1) = 0 Or,
// XOR(a[i], a[j], a[i]-1, a[j]-1) = XOR(a1...an) which we precompute Rearranged
// -> compute XOR(a[i], a[i]-1) for all i, place in a map or set so we can find
// matching j in O(1) time. In this case: 1 4 5 2 6 -> xor(0, 1) = 1 xor(4, 3) =
// 7 xor(5, 4) = 1 xor(2, 1) = 3 xor(6, 5) = 3 find all pairs such that XOR = 4
// 4 2 and 4 6, so alice can do:
// 1 3 5 1 6
// 1 3 5 2 5
//
// additionally, 4 xor 5 = 1 so:
// 1 4 1 2 6 results in 0 0 4 0 0
// 1 4 5 2 2 results in 0 0 0 0 4

int32_t main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
