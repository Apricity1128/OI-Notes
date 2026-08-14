#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

using ll = long long;

const int N = 2e5 + 5;

int n, m, tot, p[N], bel[N], fa[N], op[N];
ll a[N], tmp[N], sum[N], x[N], y[N];
std::vector<int> cur[N];
bool tag[N], used[N];

void dfs(int u) {
  bel[u] = tot;
  if (!tag[u] && !bel[p[u]]) dfs(p[u]);
  else fa[tot] = u;
}

void solve(int l, int r) {
  std::fill_n(tag, N, 0), std::fill_n(tmp, N, 0);
  std::fill_n(bel, N, 0), std::fill_n(fa, N, 0);
  std::fill_n(used, N, 0);
  for (int i = 1; i <= n; ++i) sum[i] = sum[i - 1] + a[i];
  tot = 0;
  for (int i = l; i <= r; ++i) if (op[i] == 3) tag[x[i]] = tag[y[i]] = 1;
  for (int i = 1; i <= n; ++i) if (tag[i]) ++tot, dfs(p[i]);
  for (int i = 1; i <= n; ++i) if (!bel[i]) ++tot, dfs(i);
  for (int i = 1; i <= tot; ++i) cur[i].clear();
  for (int i = 1; i <= n; ++i) cur[bel[i]].emplace_back(i);
  std::vector<int> st;
  for (int t = l; t <= r; ++t) {
    if (op[t] == 1) {
      int l = x[t], r = y[t];
      ll ans = sum[r] - sum[l - 1];
      for (auto i: st)
        ans += (lower_bound(cur[i].begin(), cur[i].end(), r + 1)
            - lower_bound(cur[i].begin(), cur[i].end(), l)) * tmp[i];
      printf("%lld\n", ans);
    }
    if (op[t] == 2) {
      int u = x[t], v = u; ll val = y[t];
      do {
        v = fa[bel[v]], tmp[bel[v]] += val;
        if (!used[bel[v]]) used[bel[v]] = 1, st.push_back(bel[v]);
        v = p[v];
      } while (bel[v] != bel[u]);
    }
    if (op[t] == 3) std::swap(p[x[t]], p[y[t]]);
  }
  for (int i = 1; i <= tot; ++i) for (auto x: cur[i]) a[x] += tmp[i];
}

int main() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
  scanf("%d", &n);
  for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
  for (int i = 1; i <= n; ++i) scanf("%d", &p[i]);
  scanf("%d", &m);
  int block = floor(sqrt(m));
  for (int i = 1; i <= m; ++i) {
    scanf("%d %lld %lld", &op[i], &x[i], &y[i]);
    if (i % block == 0) solve(i - block + 1, i);
  }
  if (m % block) solve(m / block * block + 1, m);
  return 0;
}
