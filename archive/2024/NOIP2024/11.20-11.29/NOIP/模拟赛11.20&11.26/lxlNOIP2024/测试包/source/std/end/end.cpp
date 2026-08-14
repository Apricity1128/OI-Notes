#include <bits/stdc++.h>
#define all(s) s.begin(), s.end()
using namespace std;
using ll = long long;
using ull = unsigned long long;

const int _N = 1e5 + 5;

int T;

int main() {
	freopen( "end.in" , "r" , stdin );
	freopen( "end.out" , "w" , stdout );
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int n, m; cin >> n >> m;
	vector<vector<int>> g(n + 1, vector<int>());
	vector<int> d(n + 1, 0);
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		d[u]++, d[v]++;
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	set<pair<int, int>> s;
	vector<bool> vis(n + 1, 0);
	for (int i = 1; i <= n; i++) s.insert({d[i], i});
	int ans = 0;
	while (!s.empty()) {
		auto u = *s.begin();
		ans = max(ans, u.first);
		s.erase(u);
		vis[u.second] = 1;
		for (auto v : g[u.second]) {
			if (vis[v]) continue;
			s.erase({d[v], v});
			d[v]--;
			s.insert({d[v], v});
		}
	}
	cout << ans << '\n';
}
