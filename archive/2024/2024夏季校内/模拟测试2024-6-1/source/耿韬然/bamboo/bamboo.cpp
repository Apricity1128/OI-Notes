#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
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

#define N 120
ll n, m;
ll l, r, mid;
ll h[N];

bool chk() {
	for (ll tim=mid, res=0, cur=1; cur<=n; tim=(h[cur]/mid+1)*mid) {
		// printf("%lld %lld\n", tim, cur); // test
		for (ll i=cur; i<=n; ++i) {
			if (h[i]>tim) break;
			res+=tim-h[i], cur=i+1;
			if (res>m) return 0;
		}
	}
	return 1;
}

signed main() {
	freopen("bamboo.in", "r", stdin);
	freopen("bamboo.out", "w", stdout);
	n=read(), m=read();
	for (ll i=1; i<=n; ++i) h[i]=read();
	sort(h+1, h+n+1), l=1, r=1e13;
	if (m<=1005) { // special
		for (mid=m+h[n]; mid>=1; --mid) {
			if (chk()) {printf("%lld\n", mid); return 0;}
		}
		puts("1"); return 0;
	}
	while (l<r) {
		mid=l+r>>1;
		if (chk()) l=mid+1;
		else r=mid;
	}
	printf("%lld\n", l-1);
	return 0;
}
