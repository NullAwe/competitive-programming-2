#include <iostream>
#include <vector>
#include <cstdint>
using namespace std;

#define int long long

void solve() {
    int n; cin >> n;
    vector<int> arr(n); for (int i = 0; i < n; ++i) cin >> arr[i];
    cout << arr[0];
    int lst = arr[0], ext = 0;
    for (int i = 1; i < n; ++i) {
        int x = lst - arr[i] - ext - 1;
        if (x < 0) x = -(i + 1);
        int dec = max(x / (i + 1) + 1, (int) 0);
        lst -= dec;
        ext += dec * i + arr[i] - lst;
        cout << ' ' << lst;
    }
    cout << '\n';
}

int32_t main() {
    int t; cin >> t;
    while (t--) solve();
    return 0;
}