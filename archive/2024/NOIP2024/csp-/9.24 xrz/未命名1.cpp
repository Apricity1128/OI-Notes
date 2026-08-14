#include <bits/stdc++.h>
#define ALL(v) begin(v), end(v)
#define All(v, l, r) &v[l], &v[(r) + 1]
using i64 = int64_t;
using db = double;
using std::cin;
using std::cout;
constexpr int N = 5e4 + 5;

int n, m, tot, diam;
std::array<std::vector<int>, N> G;
std::array<int, N> f, fa, dfn, low;
std::array<int, N << 1> w, q;

auto dp_circle(int u, int v) {
   auto len = 1; w[1] = f[u];
   for (auto i = v; i != u; i = fa[i]) w[++len] = f[i];
   for (auto i = 1; i <= len; ++i) w[i + len] = w[i];

   auto head = 0, tail = 0; q[0] = 1;
   for (auto i = 2; i <= (len << 1); ++i) {
      while (head <= tail && i - q[head] > (len >> 1)) head++;
      diam = std::max(diam, w[i] + i + w[q[head]] - q[head]);
      while (head <= tail && w[q[tail]] - q[tail] < w[i] - i) tail--;
      q[++tail] = i;
   }

   for (auto i = 2; i <= len; ++i)
      f[u] = std::max(f[u], w[i] + std::min(i - 1, len - i + 1));
   return ;
}

auto tarjan(int u, int ff) -> void {
   dfn[u] = low[u] = ++tot;
   for (auto v : G[u]) {
   	if (v == ff) continue;
      if (!dfn[v])
         fa[v] = u, tarjan(v, u), low[u] = std::min(low[u], low[v]);
      else low[u] = std::min(low[u], dfn[v]);
      if (low[v] > dfn[u]) {
      	cout<<u<<" "<<"\n";
         diam = std::max(diam, f[u] + f[v] + 1);
         f[u] = std::max(f[u], f[v] + 1);
      }
   }
   for (auto v : G[u])
      if (v != ff && dfn[v] > dfn[u] && fa[v] != u) dp_circle(u, v);
   return ;
}

auto main() -> int {
   std::ios::sync_with_stdio(false);
   cin.tie(nullptr), cout.tie(nullptr);

   cin >> n >> m;
   for (auto i = 1, k = 0, u = 0, v = 0; i <= m; ++i) {
      cin >> k >> u;
      for (auto j = 2; j <= k; ++j)
         cin >> v, G[u].emplace_back(v), G[v].emplace_back(u), u = v;
   }
   tarjan(1, 0);
   cout << diam << "\n";
   return 0;
}
