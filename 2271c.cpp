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

int logb(int n) {
    int d = 0;
    while(n > 0) {
        d++;
        n /= 2;
    }
    return d;
}

int exp(int n, int p) {
    int a = 1;
    for(int i = 0; i < p; i++) {
        a *= n;
    }
    return a;
}

void f(int d, int m) {
    if (d == 0) {
        cout << "0";
        return;
    } else {
        f(d - 1, m * 2);
        cout << " " << m << " ";
        f(d - 1, m * 2);
    }

}

// we want to ensure that there are as little subarrays as possible that have xor = 0. How?
// Hmm, we want to create an array with elements from 0 to n with the max beauty. But how?
// 1 - if we do 1 1 1 then the beauty is 1. The subarrays are 1, 1 and 1, 1
// 2 - 2 2 1 0 2 0 1 

// there are at least multiple possible answers - for example, 1 0 2 0 1 2 2 is an answer as well
// Let's look at a simpler problem first - how can we calculate the beauty of an array?
//
// 2 2 1 0 2 0 1
// * there are 0 current subarrays with xor 0
// * there is 1 subarray with xor 2...
// 2 1 0 2 0 1
// * there is 1 current subaray with xor 0
// * there is 1 current subarray with xor 2
// 1 0 2 0 1
// * there are 2 current subarray with xor 1
// * there is 1 current subarray with xor 3
// 0 2 0 1
// * ... as we go on there will be o(n) different subarrays I can continue. Not good :(
//
// Maybe we don't have to know how to solve this problem. So... 
//
void solve() {
  int n; cin >> n;
  int d = logb(n);
  cout << exp(2, d+1) - 1 << endl;
  f(d, 1);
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
