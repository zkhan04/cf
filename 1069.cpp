#include <iostream>
using namespace std;

#define int long long

void solve() {
  string s;
  cin >> s;

  int l = 1;
  int ml = 1;
  int curr = s[0];

  for (int i = 1; i < s.length(); i++) {
    if (s[i] == curr)
      l++;
    else {
      l = 1;
      curr = s[i];
    }

    ml = max(l, ml);
  }

  cout << ml << endl;
}

int32_t main() {
  solve();

  return 0;
}
