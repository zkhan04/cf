#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define YES cout << "yes" << endl
#define NO cout << "no" << endl

void solve() {
    int n; cin >> n;
    vector<int> a;

    for(int i = 0; i < n; i++) {
        int ai; cin >> ai;
        a.push_back(ai);
    }

    for(int i = 0; i < n; i++) {
        if (a[i] != n-i) {
            // find n-i in the array
            for(int j = i+1; j < n; j++) {
                if (a[j] == n-i) {
                    for(int k = j; k >= i; k--) {
                        cout << a[k] << ' ';
                    }
                    for(int k = j+1; k < n; k++) {
                        cout << a[k] << ' ';
                    }
                    break;
                }
            }


            break;
        } else {
            cout << a[i] << ' ';
        }
    }

    cout << endl;
    return;
}

int main() {
	int t; cin >> t;
	for(int i = 0; i < t; i++){
		solve();
	}
}
