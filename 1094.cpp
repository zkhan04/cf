#include <iostream>
using namespace std;

#define int long long

void solve() {
  int n;
  cin >> n;
  int mx = 0;
  int ans = 0;

  for (int i = 0; i < n; i++) {
    int ai;
    cin >> ai;
    mx = max(mx, ai);
    ans += (mx - ai);
  }

  cout << ans << endl;
}

int32_t main() {
  solve();

  return 0;
}
