#include <iostream>
#include <vector>
#include <set>
using namespace std;

#define ll long long

const int MOD = 1000000007;

void solve() {
    int n, k; cin >> n >> k;
    vector<pair<int, int>> mt(n);
    for (int i = 0; i < n; ++i) mt[i] = {-1, i + 1};
    set<int> skip;
    for (int i = 0; i < k; ++i) {
        int l, x, y; cin >> l >> x >> y; --l, --x, --y;
        string s; if (l) cin >> s;
        skip.insert(x + y);
        for (int j = 0; j < l / 2; ++j) {
            if (s[j] == 'R') {
                mt[x + y + 1].second = min(mt[x + y + 1].second, y + 1);
                ++y;
            } else {
                mt[x + y + 1].first = max(mt[x + y + 1].first, y);
                ++x;
            }
        }
    }
    ll ans = 1;
    for (int d = 0; d < n; ++d) {
        if (skip.count(d)) continue;
        ans = ans * (mt[d].second - mt[d].first - 1) % MOD;
    }
    cout << ans << '\n';
}

int main() {
    int t; cin >> t;
    while (t--) solve();
    return 0;
}