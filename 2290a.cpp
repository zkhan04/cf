#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <vector>

using namespace std;

void solve() {
  int a, b, c;
  cin >> a >> b >> c;

  vector<int> nums;

  nums.push_back(a);
  nums.push_back(b);
  nums.push_back(c);

  sort(nums.begin(), nums.end());

  if (nums[0] + 1 == nums[1] && nums[1] + 1 == nums[2]) {
    cout << "YES" << endl;
  } else {
    cout << "NO" << endl;
  }
}

int main() {
  int n;
  cin >> n;
  for (int i = 0; i < n; i++) {
    solve();
  }
}
