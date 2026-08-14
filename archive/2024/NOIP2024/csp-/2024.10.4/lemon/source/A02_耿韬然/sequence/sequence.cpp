#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
// #include <ctime> // 
using namespace std;
typedef long long ll;

ll read() {
	ll x=0, f=1; char ch=getchar();
	while (ch<'0'||ch>'9') {if (ch=='-') f=-1; ch=getchar();}
	while (ch>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48), ch=getchar();
	return x*f;
}

#define N 2000010
#define L 22
int n; ll ans;
int a[N];
int LOG[N];
int st1l[N][L], st2l[N][L]; // max/min on the left
int st1r[N][L], st2r[N][L]; // max/min on the right

// int st, ed; // 

int get1l(int l, int r) {
	if (a[st1l[l][LOG[r-l+1]]]<=a[st1l[r-(1<<LOG[r-l+1])+1][LOG[r-l+1]]]) {
		return st1l[l][LOG[r-l+1]];
	} else return st1l[r-(1<<LOG[r-l+1])+1][LOG[r-l+1]];
}
int get2l(int l, int r) {
	if (a[st2l[l][LOG[r-l+1]]]>=a[st2l[r-(1<<LOG[r-l+1])+1][LOG[r-l+1]]]) {
		return st2l[l][LOG[r-l+1]];
	} else return st2l[r-(1<<LOG[r-l+1])+1][LOG[r-l+1]];
}
int get1r(int l, int r) {
	if (a[st1r[l][LOG[r-l+1]]]<a[st1r[r-(1<<LOG[r-l+1])+1][LOG[r-l+1]]]) {
		return st1r[l][LOG[r-l+1]];
	} else return st1r[r-(1<<LOG[r-l+1])+1][LOG[r-l+1]];
}
int get2r(int l, int r) {
	if (a[st2r[l][LOG[r-l+1]]]>a[st2r[r-(1<<LOG[r-l+1])+1][LOG[r-l+1]]]) {
		return st2r[l][LOG[r-l+1]];
	} else return st2r[r-(1<<LOG[r-l+1])+1][LOG[r-l+1]];
}

void solve1(int l, int r) { // max on the left & min on the right.
	if (l>r) return; int xl=get1r(l, r), xr=get2l(l, r);
	if (xl<=xr) ans=max(ans, 1LL*a[xl]-a[xr]-xr+xl-1);
	solve1(l, xl-1), solve1(xl+1, xr-1), solve1(xr+1, r);
}
void solve2(int l, int r) { // min on the left & max on the right.
	if (l>r) return; int xl=get2r(l, r), xr=get1l(l, r);
	if (xl<=xr) ans=max(ans, 1LL*a[xr]-a[xl]-xr+xl-1);
	solve2(l, xl-1), solve2(xl+1, xr-1), solve2(xr+1, r);
}

signed main() {
	freopen("sequence.in", "r", stdin);
	freopen("sequence.out", "w", stdout);
	// st=clock(); // 

	for (int i=2; i<N; ++i) LOG[i]=LOG[i>>1]+1;
	n=read(), ans=-1;
	for (int i=1; i<=n; ++i) a[i]=read();
	for (int j=0; j<L; ++j) for (int i=1; i<=n; ++i) {
		if (j==0) {st1l[i][0]=st2l[i][0]=st1r[i][0]=st2r[i][0]=i; continue;}
		if (i+(1<<j)-1>n) continue;
		if (a[st1l[i][j-1]]>=a[st1l[i+(1<<j-1)][j-1]]) st1l[i][j]=st1l[i][j-1];
		else st1l[i][j]=st1l[i+(1<<j-1)][j-1];
		if (a[st2l[i][j-1]]<=a[st2l[i+(1<<j-1)][j-1]]) st2l[i][j]=st2l[i][j-1];
		else st2l[i][j]=st2l[i+(1<<j-1)][j-1];
		if (a[st1r[i][j-1]]>a[st1r[i+(1<<j-1)][j-1]]) st1r[i][j]=st1r[i][j-1];
		else st1r[i][j]=st1r[i+(1<<j-1)][j-1];
		if (a[st2r[i][j-1]]<a[st2r[i+(1<<j-1)][j-1]]) st2r[i][j]=st2r[i][j-1];
		else st2r[i][j]=st2r[i+(1<<j-1)][j-1];
	}
	// for (int j=0; j<=LOG[n]; ++j) {
	// 	for (int i=1; i<=n; ++i) {
	// 		printf("%d ", st2r[i][j]);
	// 	}
	// 	puts("");
	// }
	solve1(1, n), solve2(1, n);
	printf("%lld\n", ans);

	// ed=clock(), printf("%.2f sec\n", 1.0*(ed-st)/CLOCKS_PER_SEC); // 
	return 0;
}
