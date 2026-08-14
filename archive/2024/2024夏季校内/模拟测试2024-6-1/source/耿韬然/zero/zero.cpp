#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;

char buf[1<<20], *p1, *p2;
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)

inline ll read() {
	ll x=0, f=1; char ch=getchar();
	while (ch<'0'||ch>'9') {if (ch=='-') f=-1; ch=getchar();}
	while (ch>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48), ch=getchar();
	return x*f;
}

#define N 1000010
#define pii pair<int, int>
#define fi first
#define se second
#define mp(a, b) make_pair(a, b)
int n, a[N][2], s[N][2], ans;
vector<pair<pii, pii > > lst;
bool flag;

signed main() {
	freopen("zero.in", "r", stdin);
	freopen("zero.out", "w", stdout);
	n=read();
	for (int i=1; i<=n; ++i) a[i][1]=read();
	for (int i=1; i<=n; ++i) a[i][2]=read();
	for (int i=1; i<=n; ++i) for (int j=1; j<=2; ++j) {
		s[i][j]=s[i-1][j]+s[i][j-1]-s[i-1][j-1]+a[i][j];
	}
	for (int i=1; i<=n; ++i) for (int j=1; j<=2; ++j) {
		for (int k=i; k<=n; ++k) for (int l=j; l<=2; ++l) {
			if (s[k][l]-s[i-1][l]-s[k][j-1]+s[i-1][j-1]!=0) continue; flag=0;
			for (int ax=i; ax<=k; ++ax) for (int ay=j; ay<=l; ++ay) {
				for (int bx=ax; bx<=k; ++bx) for (int by=ay; by<=l; ++by) {
					if (ax==bx&&ay==by) continue;
					if (a[ax][ay]==a[bx][by]) {flag=1; break;}
				} if (flag) break;
			} if (flag) continue;
			lst.push_back(mp(mp(i, k), mp(j, l)));
		}
	}
	// for (auto i:lst) printf("%d %d %d %d\n", i.fi.fi, i.se.fi, i.fi.se, i.se.se);
	// printf("%lld\n", 1LL*lst.size());
	for (int i=(1<<lst.size()+1)-1; i; --i) {
		flag=0;
		for (int x=1; x<=n; ++x) for (int y=1; y<=2; ++y) {
			bool flag1=0;
			for (int j=0; j<lst.size(); ++j) if (i>>j&1) {
				if (x>=lst[j].fi.fi&&x<=lst[j].fi.se&&y>=lst[j].se.fi&&y<=lst[j].se.se) {
					if (flag1) {flag=1; break;} flag1=1;
				}
			}
			if (flag) break;
		}
		if (flag) continue;
		for (int j=0; j<lst.size(); ++j) if (i>>j&1) ++ans;
		break;
	}
	printf("%lld\n", ans);
	return 0;
}
