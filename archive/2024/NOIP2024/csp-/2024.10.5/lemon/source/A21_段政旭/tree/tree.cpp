#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
using namespace std;
const int N = 2e5 + 5;
int T, n, m, fa[N], cnt, ans;
bool vis[N];
vector<pair<int, int>> G[N];
vector<tuple<int, int, int>> E;
void add(int u, int v, int w) { G[u].emplace_back(v, w); }
void addedge(int u, int v, int w) { add(u, v, w), add(v, u, w); }
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }
int dfs(int u) {
  int ret = 0;
  vis[u] = true;
  for (auto p : G[u]) {
    int v, w;
    tie(v, w) = p;
    if (!vis[v]) ret += dfs(v) + w;
  }
  return ret;
}
int solve(int u) {
  for (int i = 1; i <= n; i++) vis[i] = false;
  return dfs(u);
}
int main() {
  freopen("tree.in", "r", stdin);
  freopen("tree.out", "w", stdout);
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> T;
  while (T--) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) G[i].clear(), fa[i] = i;
    E.clear();
    for (int i = 1, u, v; i <= m; i++)
      cin >> u >> v, addedge(u, v, i), E.emplace_back(i, u, v);
    sort(E.begin(), E.end());
    cnt = ans = 0;
    for (auto p : E) {
      int u, v, w;
      tie(w, u, v) = p;
      if ((u = find(u)) == (v = find(v))) continue;
      fa[v] = u, ans += w, ++cnt;
      if (cnt == n - 1) break;
    }
    for (int i = 1; i <= n; i++) cout << (ans == solve(i));
    cout << '\n';
  }
}