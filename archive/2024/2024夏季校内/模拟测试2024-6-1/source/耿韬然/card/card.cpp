#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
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

#define N 700010
#define da a>d[i][1]
#define db b>d[i][2]
#define dc c>d[i][3]
ll n, ans;
ll d[N][5], mx[5];
bool flag;

signed main() {
	freopen("card.in", "r", stdin);
	freopen("card.out", "w", stdout);
	n=read();
	for (ll i=1; i<=3; ++i) mx[i]=read();
	for (ll i=1; i<=n; ++i) for (ll j=1; j<=3; ++j) d[i][j]=read();
	for (ll a=1; a<=mx[1]; ++a) for (ll b=1; b<=mx[2]; ++b) for (ll c=1; c<=mx[3]; ++c) {
		flag=0; for (ll i=1; i<=n; ++i) if (!(da&&db||da&&dc||db&&dc)) flag=1;
		if (flag) continue; ++ans;
	}
	printf("%d\n", ans);
	return 0;
}
