#include <algorithm>
#include <concepts>
#include <functional>
#include <iostream>
#include <limits>
#include <vector>
#include <climits>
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

vector<int> primes(200001);
vector<int> dp(200001);

void setup() {
    for(int i = 0; i < 200001; i++) {
        primes[i] = 1;
        dp[i] = LLONG_MAX;
    }

    for(int i = 2; i < 200001; i++) {
        if (primes[i] == 1) {
            for(int j = 2 * i; j < 200001; j += i) {
                primes[j] = 0;
            }
        }
    }


}

void solve() {
  int n, k; cin >> n >> k;

  read_vector(int, v, n);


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
