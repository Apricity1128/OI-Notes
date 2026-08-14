#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct E {
    int to, nxt;
} e[4000005];
int size[2000005], n, mn = 1e9, ct, ct2, cnt[2000005];
int ts[2000005], ts2[2000005], h[2000005], c;
void Add(int x, int y) { e[++c] = { y, h[x] }, h[x] = c; }
ll ans = 0;
int p1 = 2000000;
char buf[2000005];
int gc() {
    if (p1 >= 2000000)
        fread(buf, 1, 2000000, stdin), p1 = 0;
    return buf[p1++];
}
int rd() {
    int x = 0;
    char ch = gc();
    while (ch < '0' || ch > '9') ch = gc();
    while (ch <= '9' && ch >= '0') x = x * 10 + ch - '0', ch = gc();
    return x;
}
void dfs(int x, int fa) {
    size[x] = 1;
    int mx = 0;
    for (int i = h[x], y = e[i].to; i; i = e[i].nxt, y = e[i].to)
        if (y ^ fa)
            dfs(y, x), size[x] += size[y], mx = max(mx, size[y]);
    mx = max(mx, n - size[x]);
    if (mx < mn)
        mn = mx, ct = x;
    else if (mx == mn)
        ct2 = x;
}
void dfs2(int x, int fa) {
    size[x] = 1;
    for (int i = h[x], y = e[i].to; i; i = e[i].nxt, y = e[i].to)
        if (y ^ fa)
            dfs2(y, x), size[x] += size[y];
    ans += 1ll * size[x] * (n - size[x]);
}
void dfs3(int x, int fa, bool z = 1) {
    size[x] = 1;
    for (int i = h[x], y = e[i].to; i; i = e[i].nxt, y = e[i].to)
        if (y ^ fa)
            dfs3(y, x, z), size[x] += size[y];
    if (z)
        cnt[size[x]]++;
}
void Calc(int x, int fa) {
    ts[size[x]]++, ts2[size[x]]++;
    int u = cnt[n / 2 - size[x]];
    if (size[x] <= n / 2)
        u += ts[n / 2 - size[x]];
    for (int i = h[x], y = e[i].to; i; i = e[i].nxt, y = e[i].to)
        if (y != fa)
            Calc(y, x);
    if (size[x] <= n / 2)
        u -= ts[n / 2 - size[x]],
            ans += 1ll * size[x] * (n - size[x] - (u - ts2[n / 2 - size[x]]) * (n / 2 - size[x]));
    ts2[size[x]]--;
}
void Calc2(int x, int fa) {
    if (size[x] < n / 2)
        ans += 1ll * size[x] * (n / 2 - cnt[n / 2 - size[x]] * (n / 2 - size[x]));
    for (int i = h[x], y = e[i].to; i; i = e[i].nxt, y = e[i].to)
        if (y != fa)
            Calc2(y, x);
}
int main() {
    freopen("lcc.in", "r", stdin);
    freopen("std.out", "w", stdout);
    n = rd();
    for (int i = 1, x, y; i < n; i++) x = rd(), y = rd(), Add(x, y), Add(y, x);
    if (n & 1)
        return dfs2(1, 0), cout << ans, 0;
    dfs(1, 0);
    if (mn * 2 != n)
        dfs3(ct, 0), Calc(ct, 0);
    else {
        dfs3(ct, ct2), dfs3(ct2, ct, 0), Calc2(ct2, ct);
        for (int i = 1; i <= n; i++) cnt[i] = 0;
        dfs3(ct2, ct), dfs3(ct, ct2, 0), Calc2(ct, ct2);
    }
    cout << ans;
}
