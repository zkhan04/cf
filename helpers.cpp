#include <vector>
using namespace std;
// siimplest example: searching for an element in a list
void binary_search(vector<int> v, int target) {
  int l = 0, r = v.size() - 1;
  while (l != r) {
    int mid = (l + r) / 2;
    if (v[mid] == target) {
      return mid;
    } else if (v[mid] < target) {
      l = mid + 1;
    } else {
      r = mid - 1;
    }
  }
  return -1;
}

// What does the structure of this look like?
// We set a lower and upper bound for the potential value.
// mid = upper + lower / 2
// We define a condition for when to stop searching (in this case, l == r, but
// not always.) Based on the results of a function (in this case, comparing
// v[mid] to target) there are three possible paths. how could an especially
// evil binary search function look, then?

void evil_search() {
  while (cond()) {
  }
}
