#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define YES cout << "yes" << endl
#define NO cout << "no" << endl

void solve() {
    int n, q; cin >> n >> q;
    vector<int> a, b;

    for(int i = 0; i < n; i++) {
        int ai; cin >> ai;
        a.push_back(ai);
    }

    for(int i = 0; i < n; i++) {
        int bi; cin >> bi;
        b.push_back(bi);
    }

    for(int i = 0; i < n; i++) {
        a[i] = max(a[i], b[i]);
    }

    for(int i = n-2; i >= 0; i--) {
        a[i] = max(a[i], a[i+1]);
    }

    vector<int> cumsum;

    int cs = 0;
    cumsum.push_back(cs);
    for(int i = 0; i < n; i++) {
        cs += a[i];
        cumsum.push_back(cs);
    }

    for(int i = 0; i < q; i++) {
        int l, r; cin >> l >> r;

        cout << cumsum[r] - cumsum[l-1] << ' ';
    }

    cout << endl;
}

int main() {
	int t; cin >> t;
	for(int i = 0; i < t; i++){
		solve();
	}
}
