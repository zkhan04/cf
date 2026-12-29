#include <iostream>
using namespace std;

#define int long long

void solve() {
  int n;
  cin >> n;

  int s = n * (n + 1) / 2;

  for (int i = 1; i <= n - 1; i++) {
    int ai;
    cin >> ai;
    s -= ai;
  }

  cout << s << endl;
}

int32_t main() {
  solve();

  return 0;
}
