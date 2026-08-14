#include <algorithm>
#include <iostream>
#include <utility>
using namespace std;
using i64 = long long;
const int N = 1e5 + 5;
int n, a[N], id[N], head[N], cnt;
i64 ans;
bool vis[N];
struct edge {
    int to, nxt;
} e[N << 1];
void add(int u, int v) { e[++cnt] = {v, head[u]}, head[u] = cnt; }
void addedge(int u, int v) { add(u, v), add(v, u); }
int dfs(int u, int fa) {
    int ret = a[u];
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        if (v != fa && !vis[v]) ret = max(ret, dfs(v, u));
    }
    return ret;
}
bool cmp(int x, int y) { return a[x] > a[y]; }
int main() {
    freopen("tree.in", "r", stdin);
    freopen("tree.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    // bool sub3 = true;
    bool sub4 = true;
    for (int i = 1, u, v; i <= n - 1; i++) {
        cin >> u >> v, addedge(u, v);
        // if (!(u == i && v == i + 1)) sub3 = false;
        if (!(u == 1 && v == i + 1)) sub4 = false;
    }
    // if (sub3) {
    //     sort(a + 2, a + n + 1, greater<>());
    //     a[n + 1] = a[1];
    //     for (int i = 2; i <= n; i++) ans += a[i] + max(a[i + 1], a[1]);
    //     return cout << ans, 0;
    // }
    if (sub4) {
        sort(a + 2, a + n + 1, greater<>());
        a[n + 1] = a[1];
        for (int i = 2; i <= n; i++) ans += a[i] + max(a[i + 1], a[1]);
        return cout << ans, 0;
    }
    for (int i = 1; i <= n; i++) id[i] = i;
    sort(id + 1, id + n + 1, cmp);
    for (int i = 1; i <= n; i++) {
        vis[id[i]] = true;
        for (int j = head[id[i]]; j; j = e[j].nxt) {
            int v = e[j].to;
            if (!vis[v]) ans += a[id[i]] + dfs(v, id[i]);
        }
        // cout << i << '\n';
    }
    cout << ans;
}