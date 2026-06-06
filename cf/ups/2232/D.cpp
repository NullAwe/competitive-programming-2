#include <iostream>
#include <vector>
using namespace std;

vector<int> arr;
vector<vector<int>> ans;

void move(int from, int to, int n) {
    if (n == 0) return;
    int last = arr[n - 1];
    int off = n - 1 - last;
    int third = 1;
    if (from == 1 || to == 1) third = (from == 2 || to == 2) ? 3 : 2;
    move(from, third, off);
    vector<int> arr = {n, from, to};
    ans.push_back(arr);
    if (last == 0) move(third, to, off);
    else {
        move(third, from, off);
        move(from, to, n - 1);
    }
}

void solve() {
    int n; cin >> n;
    arr.resize(n); for (int i = 0; i < n; ++i) cin >> arr[i];
    for (int i = 0; i < n; ++i) if (arr[i] > i) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    ans = vector<vector<int>>();
    move(1, 3, n);
    cout << ans.size() << '\n';
    for (vector<int> arr : ans) {
        cout << arr[0] << ' ' << arr[1] << ' ' << arr[2] << '\n';
    }
}

int main() {
    int t; cin >> t;
    while (t--) solve();
    return 0;
}