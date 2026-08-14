#include <bits/stdc++.h>
using namespace std;

#define int long long
#define lson o << 1
#define rson o << 1 | 1
#define mid (l + r >> 1)

const int INF = 1e17;

int Q, n, m, cnt, mn[1005], p[1005];
int ee, h[1005], nex[1005 << 1], to[1005 << 1];
pair<int, int> a[1005];
int dfn[1005], mk[1005], dep[1005], fa[1005], siz[1005], son[1005], top[1005];
struct segtree {
    int mn, laz;
} t[1005 << 2];

void init_() {
    cnt = 0;
    ee = 0, memset(h, 0, sizeof(h));
    memset(dep, 0, sizeof(dep));
    memset(dfn, 0, sizeof(dfn));
    memset(mk, 0, sizeof(mk));
    memset(son, 0, sizeof(son));
    memset(p, 0, sizeof(p));
    for (int i = 0; i <= n + 1; i++) h[i] = dep[i] = dep[i] = dfn[i] = mk[i] = son[i] = p[i] = 0;
}

void addedge(int x, int y) { nex[++ee] = h[x], to[ee] = y, h[x] = ee; }

void dfs(int x, int pre, int d) {
    int lf = 1;
    for (int i = h[x]; i; i = nex[i])
        if (to[i] != pre)
            lf = 0, mn[to[i]] = min(mn[to[i]], mn[x]), dfs(to[i], x, d + 1);
    if (lf == 1)
        a[++cnt] = make_pair(d, x);
}

void dfs1(int x, int pre) {
    dep[x] = dep[pre] + 1, siz[x] = 1, fa[x] = pre;
    for (int i = h[x]; i; i = nex[i])
        if (to[i] != pre) {
            dfs1(to[i], x);
            siz[x] += siz[to[i]];
            if (siz[to[i]] > siz[son[x]])
                son[x] = to[i];
        }
}

void dfs2(int x, int tp) {
    dfn[x] = ++dfn[0], top[x] = tp, mk[dfn[x]] = x;
    if (!son[x])
        return;
    dfs2(son[x], tp);
    for (int i = h[x]; i; i = nex[i])
        if (to[i] != fa[x] && to[i] != son[x])
            dfs2(to[i], to[i]);
}

void build(int o, int l, int r) {
    t[o].mn = INF, t[o].laz = 0;
    if (l == r) {
        t[o].mn = mn[mk[l]];
        return;
    }
    build(lson, l, mid), build(rson, mid + 1, r);
    t[o].mn = min(t[lson].mn, t[rson].mn);
}

void pushdown(int o) {
    if (t[o].laz) {
        t[lson].mn += t[o].laz, t[lson].laz += t[o].laz;
        t[rson].mn += t[o].laz, t[rson].laz += t[o].laz;
    }
    t[o].laz = 0;
}

void modify(int o, int l, int r, int ql, int qr, int v) {
    if (l >= ql && r <= qr) {
        t[o].mn += v, t[o].laz += v;
        return;
    }
    pushdown(o);
    if (ql <= mid)
        modify(lson, l, mid, ql, qr, v);
    if (qr > mid)
        modify(rson, mid + 1, r, ql, qr, v);
    t[o].mn = min(t[lson].mn, t[rson].mn);
}

void modify_(int x, int y, int v) {
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        modify(1, 1, n, dfn[top[x]], dfn[x], v);
        x = fa[top[x]];
    }
    if (dep[x] < dep[y])
        modify(1, 1, n, dfn[x], dfn[y], v);
    else
        modify(1, 1, n, dfn[y], dfn[x], v);
}

int query(int o, int l, int r, int ql, int qr) {
    if (l >= ql && r <= qr)
        return t[o].mn;
    pushdown(o);
    int res = INF;
    if (ql <= mid)
        res = min(res, query(lson, l, mid, ql, qr));
    if (qr > mid)
        res = min(res, query(rson, mid + 1, r, ql, qr));
    return res;
}

int query_(int x, int y) {
    int res = INF;
    while (top[x] != top[y]) {
        if (dep[top[x]] > dep[top[y]]) {
            res = min(query(1, 1, n, dfn[top[x]], dfn[x]), res);
            x = fa[top[x]];
        } else {
            res = min(query(1, 1, n, dfn[top[y]], dfn[y]), res);
            y = fa[top[y]];
        }
    }
    if (dep[x] > dep[y])
        res = min(query(1, 1, n, dfn[y], dfn[x]), res);
    else
        res = min(query(1, 1, n, dfn[x], dfn[y]), res);
    return res;
}

signed main() {
    freopen("a.in", "r", stdin);
    freopen("a.out", "w", stdout);
    cin >> Q;
    while (Q--) {
        scanf("%lld%lld", &n, &m);
        init_();
        for (int i = 2, x; i <= n && scanf("%lld", &x); i++) addedge(i, x), addedge(x, i);
        mn[1] = INF, dep[1] = 0;
        for (int i = 2; i <= n; scanf("%lld", mn + i), i++)
            ;
        dfs(1, 0, 0);
        sort(a + 1, a + 1 + cnt);
        dfs1(1, 0), dfs2(1, 1);
        build(1, 1, n);
        for (int i = 1; i <= cnt; i++) {
            int s = query_(1, a[i].second);
            modify_(1, a[i].second, -s);
            p[a[i].first] += s;
        }
        int sum = 0, ans = 0;
        for (ans = 1; ans <= n; ans++) {
            sum += p[ans];
            m -= sum;
            if (m <= 0)
                break;
        }
        if (m <= 0) {
            printf("%lld\n", ans);
            continue;
        }
        ans--;
        ans += m / sum;
        if (m % sum > 0)
            ans++;
        printf("%lld\n", ans);
    }

    return 0;
}
