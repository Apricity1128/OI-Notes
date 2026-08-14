#include <bits/stdc++.h>
#define ll long long
using namespace std;

namespace vbzIO {
	char ibuf[(1 << 20) + 1], *iS, *iT;
//	#if ONLINE_JUDGE
//	#define gh() (iS == iT ? iT = (iS = ibuf) + fread(ibuf, 1, (1 << 20) + 1, stdin), (iS == iT ? EOF : *iS++) : *iS++)
//	#else
	#define gh() getchar()
//	#endif
	#define rd read
	#define wr write
	#define pc putchar
	#define pi pair<int, ll>
	#define mp make_pair
	#define fi first
	#define se second
	#define pb push_back
	#define ins insert
	#define era erase
	inline int read () {
		char ch = gh();
		int x = 0;
		bool t = 0;
		while (ch < '0' || ch > '9') t |= ch == '-', ch = gh();
		while (ch >= '0' && ch <= '9') x = (x << 1) + (x << 3) + (ch ^ 48), ch = gh();
		return t ? ~(x - 1) : x;
	}
	inline void write(ll x) {
		if (x < 0) {
			x = ~(x - 1);
			putchar('-');
		}
		if (x > 9)
			write(x / 10);
		putchar(x % 10 + '0');
	}
}
using vbzIO::read;
using vbzIO::write;

const int N = 1e5 + 100;
const int T = (1 << 8) + 100;
const int inf = 0x3f3f3f3f;
int n, a[N], vs[N], vc[10], f[N][10], g[10][10], ct[10][T];
char s[N];
vector<int> c[N];
pi ans;

void chk(pi &x, pi y) {
	if (y.fi > x.fi) x = y;
	else if (y.fi == x.fi) x.se += y.se;
}

void init() {
	memset(f, inf, sizeof(f));
	memset(g, inf, sizeof(g));
	for (int i = 0; i <= 7; i++) {
		queue<int> q;
		for (int j = 0; j <= 7; j++) vc[j] = 0;
		for (int j = 1; j <= n; j++) vs[j] = 0;
		for (int j : c[i]) 
			q.push(j), f[j][i] = 0, vs[j] = 1;
		g[i][i] = 0, vc[i] = 1;
		while (!q.empty()) {
			int u = q.front(); q.pop();
			if (u > 1) { 
				int v = u - 1;
				if (!vs[v]) 
					f[v][i] = f[u][i] + 1, vs[v] = 1, q.push(v);
			}
			if (u < n) {
				int v = u + 1;
				if (!vs[v]) 
					f[v][i] = f[u][i] + 1, vs[v] = 1, q.push(v);
			}
			if (vc[a[u]]) continue;
			vc[a[u]] = 1, g[a[u]][i] = f[u][i];
			for (int v : c[a[u]]) 
				if (!vs[v]) 
					f[v][i] = f[u][i] + 1, vs[v] = 1, q.push(v);
		}
	}
}

int st(int x) {
	int res = 0;
	for (int i = 0; i <= 7; i++) 
		if (f[x][i] == g[a[x]][i] + 1) res |= (1 << i);
	return res;
}

int main() {
	n = rd(), scanf("%s", s + 1);
	for (int i = 1; i <= n; i++) 
		a[i] = s[i] - 'a', c[a[i]].pb(i);
	init();
	for(int i=0;i<=7;i++) {
		for(int j=1;j<=n;j++) {
			printf("%d ",f[j][i]);
		}
		printf("\n");
	}
	for (int i = 2; i <= n; i++) {
		for (int j = max(1, i - 15); j <= i - 1; j++) {
			int tp = i - j;
			for (int k = 0; k <= 7; k++) tp = min(tp, f[i][k] + f[j][k] + 1);
			chk(ans, mp(tp, 1));
		}
	}
	for (int i = 17; i <= n; i++) {
		ct[a[i - 16]][st(i - 16)]++;
		for (int j = 0; j <= 7; j++) {
			for (int k = 0; k <= (1 << 8) - 1; k++) {
				if (!ct[j][k]) continue;
				int w = n + 1;
				for (int l = 0; l <= 7; l++) 
					w = min(w, f[i][l] + g[j][l] + ((k >> l) & 1) + 1);
				chk(ans, mp(w, ct[j][k]));
			}
		} 
	}
	wr(ans.fi), pc(' '), wr(ans.se);
	return 0;
}
