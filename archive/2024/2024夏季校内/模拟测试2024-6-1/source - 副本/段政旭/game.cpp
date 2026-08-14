#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;
using i64 = long long;
const int N = 1e5 + 5;
const i64 INF = 0x3f3f3f3f3f3f3f3f;
int n, m, a[N];
struct segtree {
    struct node {
        i64 min = INF, add;
    } t[N << 2];
    void pushup(int rt) { t[rt].min = min(t[rt << 1].min, t[rt << 1 | 1].min); }
    void push(int rt, i64 k) { t[rt].min += k, t[rt].add += k; }
    void pushdown(int rt) { push(rt << 1, t[rt].add), push(rt << 1 | 1, t[rt].add), t[rt].add = 0; }
    void update(int rt, int l, int r, int x, int y, i64 k) {
        if (x <= l && r <= y) return push(rt, k);
        pushdown(rt);
        int mid = (l + r) >> 1;
        if (x <= mid) update(rt << 1, l, mid, x, y, k);
        if (y >= mid + 1) update(rt << 1 | 1, mid + 1, r, x, y, k);
        pushup(rt);
    }
    void update(int rt, int l, int r, int x, int k) {
        if (l == r) return void(t[rt].min = k);
        pushdown(rt);
        int mid = (l + r) >> 1;
        if (x <= mid) update(rt << 1, l, mid, x, k);
        else update(rt << 1 | 1, mid + 1, r, x, k);
        pushup(rt);
    }
    i64 query(int rt, int l, int r, int x, int y) {
        if (y < l || r < x) return INF;
        if (x <= l && r <= y) return t[rt].min;
        pushdown(rt);
        int mid = (l + r) >> 1;
        i64 ret = INF;
        if (x <= mid) ret = min(ret, query(rt << 1, l, mid, x, y));
        if (y >= mid + 1) ret = min(ret, query(rt << 1 | 1, mid + 1, r, x, y));
        return ret;
    }
    i64 query(int rt, int l, int r, int x) {
        if (l == r) return t[rt].min;
        pushdown(rt);
        int mid = (l + r) >> 1;
        if (x <= mid) return query(rt << 1, l, mid, x);
        return query(rt << 1 | 1, mid + 1, r, x);
    }
} seg1, seg2, seg3;
int main() {
    freopen("game.in", "r", stdin);
    freopen("game.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> a[i];
    a[0] = 1;
    seg1.update(1, 1, n, n, 0);
    seg2.update(1, 1, n, n, n);
    seg3.update(1, 1, n, n, -n);
    for (int i = 1; i <= m; i++) {
        seg1.update(1, 1, n, 1, n, abs(a[i - 1] - a[i]));
        i64 x = seg1.query(1, 1, n, a[i - 1]);
        // +1, +2, +3, +4, +cur, +6, +7, +8, +9
        //                 +0  , +1, +2, +3, +4
        i64 y = seg2.query(1, 1, n, a[i], n) - a[i];
        // -1, -2, -3, -4, -cur
        // +4, +3, +2, +1, +0
        i64 z = seg3.query(1, 1, n, 1, a[i]) + a[i];
        seg2.update(1, 1, n, 1, n, abs(a[i - 1] - a[i]));
        seg3.update(1, 1, n, 1, n, abs(a[i - 1] - a[i]));
        seg1.update(1, 1, n, a[i - 1], min({x, y, z}));
        seg2.update(1, 1, n, a[i - 1], min({x, y, z}) + a[i - 1]);
        seg3.update(1, 1, n, a[i - 1], min({x, y, z}) - a[i - 1]);
        // for (int j = 1; j <= n; j++) {
        //     f[i][j] = min(f[i][j], f[i - 1][j] + abs(a[i - 1] - a[i]));
        //     f[i][a[i - 1]] = min(f[i][a[i - 1]], f[i - 1][j] + abs(j - a[i]));
        // }
    }
    cout << seg1.query(1, 1, n, 1, n);
}