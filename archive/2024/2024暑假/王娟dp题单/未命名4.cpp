#include<bits/stdc++.h>
#define eb emplace_back
#define ep emplace
using namespace std;

using ll = long long;
constexpr int N = 1e5 + 5, P = 1e9 + 7;

inline void inc(ll &x, ll y) {(x += y) %= P;}

int n, k, sz[N]; vector<int> g[N];
ll f[N][205], tmp[205], a[205], s[205][205], fac = 1, ans;

void dfs(int x, int fa) {
	f[x][0] = sz[x] = 1;
	for(int y : g[x]) {
		if(y == fa) continue;
		dfs(y, x);
		for(int i = 0; i <= k; ++ i) tmp[i] = f[x][i];
		for(int i = 0; i <= min(sz[x], k); ++ i) {
			for(int j = 0; j <= min(k - i, sz[y]); ++ j) {
				int val = tmp[i] * f[y][j] % P;
				inc(f[x][i + j], val), inc(a[i + j], val);
				if(i + j < k) inc(f[x][i + j + 1], val), inc(a[i + j + 1], val);
			} 
		}
		sz[x] += sz[y];
		inc(f[x][0], f[y][0]);
		for(int i = 1; i <= k; ++ i) inc(f[x][i], f[y][i] + f[y][i - 1]);
		cout<<x<<" "<<y<<" "<<f[x][0]<<endl;
	}
	cout<<"x:"<<x<<endl;
	cout<<f[x][0]<<" "<<f[x][1]<<endl;
}

int main() {
	cin.tie(0)->sync_with_stdio(0);
	cin >> n >> k;
	s[0][0] = 1;
	for(int i = 1; i <= k; ++ i) {
		for(int j = 1; j <= i; ++ j) {
			inc(s[i][j], s[i - 1][j] * j + s[i - 1][j - 1]);
		}
	}
	for(int i = 1; i <= n - 1; ++ i) {
		int x, y; cin >> x >> y;
		g[x].eb(y);
		g[y].eb(x);
	}
	dfs(1, 0);
	for(int i = 1; i <= k; ++ i) {
		fac = fac * i % P;
		cout<<a[i]<<" ";
		inc(ans, fac * s[k][i] % P * a[i]);
	}
	cout << ans << '\n';
	return 0;
}
