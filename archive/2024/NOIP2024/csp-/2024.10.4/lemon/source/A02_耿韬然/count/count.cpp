#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
// #include <tuple>
#include <set>
#include <unordered_set>
using namespace std;
typedef long long ll;

ll read() {
	ll x=0, f=1; char ch=getchar();
	while (ch<'0'||ch>'9') {if (ch=='-') f=-1; ch=getchar();}
	while (ch>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48), ch=getchar();
	return x*f;
}

#define mod 1000000007
#define N 1010
int T;
int n, m, k, q;
ll ans;
bool b[N][N];
bool cur[N][N];

const int dirx[5]={0, -1,0,1,0};
const int diry[5]={0, 0,-1,0,1};

// typedef unordered_set<int> ans_case;
// #define fi first
// #define se second
// vector<ans_case> mp;
// void calc() {
// 	++ans; ans_case a;
	// for (int i=1; i<=n; ++i) for (int j=1; j<=m; ++j) {
	// 	if (cur[i][j]) a.insert((i-1)*m+j);
	// }
	// mp.push_back(a);
// }

void dfs(int dep, int lim) {
	if (dep==k+1) return ++ans, void();//calc();
	for (int i=lim; i<=n*m; ++i) {
		int x=(i-1)/m+1, y=(i-1)%m+1;
		// printf("%d %d %d\n", i, x, y);
		if (b[x][y]) continue;
		bool flag=0;
		for (int dir=0; dir<5; ++dir) {
			int x1=x+dirx[dir], y1=y+diry[dir];
			// if (x1<1||x1>n||y1<1||y1>m) continue;
			if (cur[x1][y1]) {flag=1; break;}
		}
		// printf("%d ", flag);
		if (flag) continue;
		// printf("d=%d x=%d y=%d\n", dep, x, y);
		cur[x][y]=1, dfs(dep+1, (x-1)*m+y+1), cur[x][y]=0;
	}
}

signed main() {
	freopen("count.in", "r", stdin);
	freopen("count.out", "w", stdout);
	T=read();
	while (T--) {
		n=read(), m=read(), k=read(), q=read(), ans=0;
		memset(b, 0, sizeof(b));//, mp.clear();
		while (q--) {int x=read(), y=read(); b[x][y]=1;}
		dfs(1, 1);
		printf("%d\n", ans%mod);
		// printf("%d\n", mp.size());
		// printf("%d\n", unique(mp.begin(), mp.end())-mp.begin());
		// for (ans_case x:mp) {for (int i:x) printf("%d ", i); puts("");}
		// T=0; // 
	}
	return 0;
}
