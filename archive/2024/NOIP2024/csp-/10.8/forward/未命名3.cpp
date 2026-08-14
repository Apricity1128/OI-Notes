#include<bits/stdc++.h>
using namespace std;
const int mod = 998244353;
struct Matrix {
	int data[405][405], h, l;
	inline Matrix() {
		memset(data, 0, sizeof(data));
	}
	inline Matrix operator* (const Matrix op)const {
		Matrix ans;
		ans.h = h, ans.l = op.l;
		for (int i = 1; i <= h; i++) {
			for (int j = 1; j <= op.l; j++) {
				for (int k = 1; k <= l; k++) {
					ans.data[i][j] = (ans.data[i][j] + data[i][k] * 1ll * op.data[k][j] % mod) % mod;
				}
			}
		}
		return ans;
	}
};
Matrix jie[55];
Matrix cnt, ans;
int vis[205][205], d[205];
int n, m, qwe, s, t;
inline void print() {
	for (int i = 1; i <= n; i++) cout << ans.data[1][i] << "=";
	cout << "\n";
	for (int i = 1; i <= n; i++) cout << ans.data[1][n + i] << "=";
	cout << "\n";
	cout << "------------------\n";
}
signed main() {
//	freopen("forward.in", "r", stdin);
//	freopen("forward.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n >> m >> qwe >> s >> t;
	int p, q;
	for (int i = 1; i <= m; i++) {
		cin >> p >> q;
		vis[p][q] = vis[q][p] = 1;
		d[p]++, d[q]++;
	}

	cnt.h = cnt.l = 2 * n;
	for (int i = 1; i <= n; i++) cnt.data[i][i + n] = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (vis[i][j]) {
				cnt.data[i][j] = 1;
			}
		}
		cnt.data[i + n][i] = mod + 1 - d[i];
	}
	for(int i=1;i<=2*n;i++) {
		for(int j=1;j<=2*n;j++) cout<<cnt.data[i][j]<<" ";
		cout<<endl;
	}
	jie[0] = cnt;
	for (int i = 1; i <= 30; i++) {
		jie[i] = jie[i - 1] * jie[i - 1];
	}
	int k;
	while (qwe--) {
		cin >> k;
		ans.h = 1, ans.l = 2 * n;
		memset(ans.data, 0, sizeof(ans.data));
		ans.data[1][s] = 1;
		if (k <= 1) {
			ans = ans * jie[0];
		} else {
			ans = ans * jie[1];
			ans.data[1][s] = 0;
			k -= 2;
			for (int i = 30; i >= 0; i--) {
				if ((k >> i) & 1)	ans = ans * jie[i];
			}
		}
		cout << ans.data[1][t] << "\n";
	}
}
