#include<bits/stdc++.h>
#define il inline
#define re register
#define ll long long
#define ull unsigned ll
#define uint unsigned int
#define umap unordered_map
#define uset unordered_set
#define mset multiset
#define IT iterator
#define pr pair
#define pq priority_queue
#define mpr make_pair
#define pii pr <int, int>
#define graph std :: vector <std :: pii>
#define int ll
#define checkmemory std :: cerr << (&m2 - &m1) / 1024.0 / 1024 << std :: endl;
bool m1;
const int N = 5e1 + 5, M = 2e4 + 5, inf = 0x3f3f3f3f3f3f3f3f;
const double pi = acos(-1);
il int R () {
    int s = 0, f = 1; char ch = getchar();
    while (!isdigit(ch)) f = (ch == '-') ? -1 : 1, ch = getchar();
    while (isdigit(ch)) s = (s << 3) + (s << 1) + (ch ^ 48), ch = getchar(); 
    return s * f; 
}
il void File () {
    freopen("bag.in", "r", stdin);
    freopen("bag.out", "w", stdout);
    return ;
}
int n, m, a[N], L, C, pos, f[N][M], vis[M], ans[M];
std :: pq <std :: pii> q;
il void dijk (int *dis) {
    while (!q.empty()) {
        int u = q.top().second; q.pop();
        for (int i = 1; i <= pos; i++) {
            int v = (u + a[i]) % a[1];
            if (dis[v] > dis[u] + a[i]) {
                dis[v] = dis[u] + a[i];
                if (!vis[v]) q.push({-dis[v], v});
            }
        }
    }
    return ;
}
bool m2;
signed main () {
    File();
    n = R(), m = R();
    for (int i = 1; i <= n; i++) a[i] = R();
    std :: sort(a + 1, a + 1 + n);
    L = R(), C = R();
    for (int i = 1; i <= n; i++) pos += (a[i] < L);
    std :: memset(f, 0x3f, sizeof(f)); f[0][0] = 0;
    for (int i = 0; i <= C; i++) {
        while (!q.empty()) q.pop();
        std :: memset(vis, 0, sizeof(vis));
        for (int j = 0; j < a[1]; j++) {
            if (f[i][j] != inf) q.push({-f[i][j], j}), vis[j] = 1;
        }
        dijk(f[i]);
        for (int j = 0; j < a[1]; j++) {
            for (int k = pos + 1; k <= n; k++) {
                f[i + 1][(j + a[k]) % a[1]] = std :: min(f[i][j] + a[k], f[i + 1][(j + a[k]) % a[1]]);
            }
        }
    }
    for (int i = 0; i < a[1]; i++) {
        ans[i] = inf;
        for (int j = 0; j <= C; j++) ans[i] = std :: min(ans[i], f[j][i]);
    }
    while (m--) {
        int w = R();
        puts((ans[w % a[1]] <= w) ? ("Yes") : ("No"));
    }
    return 0;
}
