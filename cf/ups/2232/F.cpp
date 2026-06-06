#include <iostream>
#include <assert.h>
#include <cstdint>
using namespace std;

#define int long long

int _g(int a, int b) {
    return b == 0 ? a : _g(b, a % b);
}

int _g2(int a, int b, int& x, int& y) {
    if (b == 0) {
        x = 1, y = 0;
        return a;
    }
    int x1, y1;
    int d = _g2(b, a % b, x1, y1);
    x = y1, y = x1 - y1 * (a / b);
    return d;
}

struct Solutions {

    int n;
    int a_base, a_inc;
    int b_base, b_inc; // treat b as backwards.

    Solutions(int sols, int a, int da, int b, int db) : n(sols), a_base(a), a_inc(da), b_base(b), b_inc(db) {}

    int iter() { // 0 if normal, 1 if no solution, 2 if equiv.
        // restrict a_base and a_inc to existing on current set of b_base and b_inc,
        // then restrict b_base and b_inc to have the same indices.
        int x, y;
        int d = _g2(a_inc, b_inc, x, y);
        int diff = b_base - a_base;
        int mn = min(b_base, a_base);
        a_base -= mn, b_base -= mn;
        a_base /= d, a_inc /= d, b_base /= d, b_inc /= d, diff /= d;
        int ka = x * diff;
        int kb = y * diff; // should be negative.
        int target = (((kb % a_inc) + a_inc) % a_inc);
        if (target) target -= a_inc;
        diff = (target - kb) / a_inc;
        ka -= diff * b_inc;
        kb = -target;
        // check range:
        int n_base = b_base + kb * b_inc; // same as new b_base (prospective, before range check).
        int n_diff = a_inc * b_inc;
        int max_b = b_base + (n - 1) * b_inc;
        if (max_b < n_base) return 1;
        int n_max = (max_b - n_base) / n_diff * n_diff + n_base;
        // a range:
        if (n_base < a_base) n_base = ((a_base - n_base) / n_diff + 1) * n_diff + n_base;
        int max_a = a_base + (n - 1) * a_inc;
        if (max_a < n_base) return 1;
        n_max = min(n_max, (max_a - n_base) / n_diff * n_diff + n_base);
        // update:
        int old_n = n;
        n = (n_max - n_base) / n_diff + 1;
        if (n == old_n) return 2;
        int a_idx = (n_base - a_base) / a_inc;
        int a_idx_diff = b_inc;
        int a_idx_last = a_idx + a_idx_diff * (n - 1);
        a_base = n_base, a_inc = n_diff;
        b_base = max_b - a_idx_last * b_inc;
        b_inc = b_inc * a_idx_diff;
        return 0;
    }
};

void solve() {
    int n, a, b, k; cin >> n >> a >> b >> k;
    int g = _g(a, b);
    if (k % g || k < min(a, b)) {
        cout << "0\n";
        return;
    }
    a /= g, b /= g, k /= g;
    if (a == b) {
        cout << n << '\n';
        return;
    }
    int first = 0, cur = 0;
    while (k >= cur && (k - cur) % a == 0) {
        ++first;
        int t = (k - cur) / a;
        cur = b * t;
    }
    if (first > n - 2) {
        cout << min(first, n) << '\n';
        return;
    }
    n -= first + 1;
    // solve a * ka + b * kb = k:
    int ka, kb;
    _g2(a, b, ka, kb);
    ka *= k, kb *= k;
    int min_ka = ((ka % b) + b) % b;
    int diff = (min_ka - ka) / b;
    ka += diff * b, kb -= diff * a;
    if (kb < 0 || ka < 0) {
        cout << 0 << '\n';
        return;
    }
    int min_kb = kb % a;
    diff = (kb - min_kb) / a;
    int max_ka = min_ka + diff * b;
    int _n = (max_ka - min_ka) / b + 1;
    int a_base = min_ka, a_inc = b, b_base = min_kb, b_inc = a;
    Solutions sol(_n, a_base, a_inc, b_base, b_inc);
    int ans = 2;
    while (true) {
        int res = sol.iter();
        if (res == 2) {
            cout << n + first << '\n';
            return;
        }
        if (res == 1) break;
        ++ans;
    }
    cout << first + (n / ans) * (ans - 1) + n % ans << '\n';
}

int32_t main() {
    int t; cin >> t;
    while (t--) solve();
    return 0;
}