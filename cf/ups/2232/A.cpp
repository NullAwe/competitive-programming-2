#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
using namespace std;

void solve() {
    int n; cin >> n;
    vector<int> arr(n); for (int i = 0; i < n; ++i) cin >> arr[i];
    set<int> s;
    map<int, int> m;
    for (int num : arr) {
        s.insert(num);
        ++m[num];
    }
    int bef = 0, ans = n / 2;
    for (int num : s) {
        int aft = n - bef - m[num];
        ans = min(ans, max(bef, aft));
        bef += m[num];
    }
    cout << ans << '\n';
}

int main() {
    int t; cin >> t;
    while (t--) solve();
    return 0;
}