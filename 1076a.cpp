#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define NO cout << "no" << endl
#define YES cout << "yes" << endl

void solve() {
    int a; cin >> a;

    int n, s, x; cin >> n >> s >> x;

    int sum = 0;

    for (int i = 0; i < n; i++) {
        int a; cin >> a; sum += a;
    }

    if (sum > s) {
        NO;
        return;
    }

    if ((s - sum) % x != 0) {
        NO;
        return;
    }

    YES;
}

int main() {
	int t; cin >> t;
	for(int i = 0; i < t; i++){
		solve();
	}
}
