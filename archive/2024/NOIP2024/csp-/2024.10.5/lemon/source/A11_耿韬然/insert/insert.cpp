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

#define N 5000010
#define INF 0x7f7f7f7f
int n, k, v; ll sum, ans;
int a[N];
int d1[N], d2[N];
ll s1[N], s2[N];
int pre[N], suf[N];
int q[N], l, r;

void pcs(int m, int d[]) {
	l=1, r=0;
	for (int i=1; i<=n; ++i) {
		while (l<=r&&a[q[r]]<=a[i]) --r;
		q[++r]=i;
		while (l<=r&&q[l]<=i-m) ++l;
		if (i>=m) d[i-m+1]=a[q[l]];
	}
}

signed main() {
	freopen("insert.in", "r", stdin);
	freopen("insert.out", "w", stdout);
	n=read(), k=read(), v=read(), ans=-INF;
	for (int i=1; i<=n; ++i) a[i]=read(), sum+=a[i];
	for (int i=1; i<=n; ++i) pre[i]=max(pre[i-1], a[i]);
	for (int i=n; i; --i) suf[i]=max(suf[i+1], a[i]);
	if (k==1) return printf("%lld\n", sum+v), 0;
	pcs(k, d1), pcs(k-1, d2);
	for (int i=1; i<=n-k+1; ++i) s1[i]=s1[i-1]+d1[i];
	for (int i=1; i<=n-k+2; ++i) d2[i]=max(d2[i], v);
	for (int i=1; i<=n-k+2; ++i) s2[i]=s2[i-1]+d2[i];
	for (int pos=k; pos<=n-k+2; ++pos) { // 插到i前面
		ll cur=0;
		cur+=s1[pos-k];
		cur+=s1[n-k+1]-s1[pos-1];
		cur+=s2[pos]-s2[pos-k];
		ans=max(ans, cur);
	}
	ll cur=max(pre[k-1], v)+s1[n-k+1];
	ans=max(cur, ans);
	cur=max(suf[n-k+2], v)+s1[n-k+1];
	ans=max(cur, ans);
	printf("%lld\n", ans);
	return 0;
}
