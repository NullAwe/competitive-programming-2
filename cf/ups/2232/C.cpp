#include <iostream>
#include <vector>
#include <cstdint>
using namespace std;

#define int long long

void solve() {
    int n, x, s; cin >> n >> x >> s;
    string f; cin >> f;
    vector<int> arr;
    int is = 0;
    for (int i = 0; i < n; ++i) {
        if (f[i] == 'I' && is >= x) {
            continue;
        }
        is += f[i] == 'I';
        arr.push_back(f[i] == 'A' ? 2 : (f[i] == 'E'));
    }
    n = arr.size();
    for (int i = 0; i < n; ++i)
        if (arr[i] == 2 && is < x) arr[i] = 0, ++is;
    // can absorb for prefix, assuming that A == I:
    int cnt = 0;
    vector<pair<int, int>> p(n + 1); // {ans, extra}
    p[0] = {0, 0};
    for (int i = 0; i < n; ++i) {
        p[i + 1] = p[i];
        if (arr[i] == 1) {
            if (!p[i + 1].second) continue;
            ++p[i + 1].first, --p[i + 1].second;
        } else if (cnt < x) {
            ++p[i + 1].first, p[i + 1].second += s - 1, ++cnt;
        }
    }
    int l = -1, r = n;
    while (l <= r) {
        int nl = l + 1, nr = r - 1;
        while (nl < n && arr[nl] != 2) ++nl;
        while (nr >= 0 && arr[nr] != 0) --nr;
        if (nl < nr) l = nl, r = nr;
        else break;
    }
    int ans = 0, cur = 0;
    for (int i = 0; i < n; ++i) {
        if (arr[i] == 0) ++ans, cur += s - 1;
        else if (cur) ++ans, --cur;
    }
    int ans2 = 0;
    cur = 0;
    for (int i = 0; i < n; ++i) {
        if (arr[i] == 0 || (arr[i] == 2 && i <= l)) {
            if (i >= r) continue;
            ++ans2, cur += s - 1;
        } else if (cur) ++ans2, --cur;
    }
    ans = max(ans, ans2);
    if (l < 0) {
        cout << ans << '\n';
        return;
    }
    vector<int> su(n + 1);
    for (int i = n - 1; i >= 0; --i) su[i] = su[i + 1] + (arr[i] > 0);
    cur = 0;
    int track = 0, extra = 1;
    for (int i = l + 1; i <= r; ++i) {
        if (arr[i] && cur) --cur, ++track;
        else if (arr[i]) ++extra;
        else cur += s - 1, ++track;
    }
    while (l >= 0 && r < n) {
        int aft = su[r + 1];
        x = min(aft, cur);
        aft += extra - x;
        int comp = p[l].first + min(p[l].second, aft) + x + track;
        ans = max(ans, comp);
        while (--l >= 0) {
            if (arr[l]) ++extra;
            else {
                ++track;
                x = min(s - 1, extra);
                extra -= x;
                track += x;
                cur += (s - 1) - x;
            }
            if (arr[l] == 2) break;
        }
        while (++r < n) {
            if (arr[r] && cur) --cur, ++track;
            else if (arr[r]) ++extra;
            else cur += s - 1, ++track;
            if (arr[r] == 0) break;
        }
    }
    cout << ans << '\n';
}

int32_t main() {
    int t; cin >> t;
    while (t--) solve();
    return 0;
}
