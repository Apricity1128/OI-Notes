#include<bits/stdc++.h>
using namespace std;
#define int long long
int read(){
	int x = 0; char c = getchar(); int f = 1;
	while(c < '0' || c > '9'){
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		x = x * 10 + c - '0';
		c = getchar();
	}
	return x * f;
}
const int maxn = 20005;
int sum1[maxn],sum2[maxn];
int a[maxn],b[maxn],n,k;
int dp[505][20005];
int ct(int x,int y){
	return (sum1[y] - sum1[x-1]) * (sum2[y] - sum2[x-1]);
}
void solve(int x,int y,int xx,int yy,int i)
{
	if(y < x) return;
	yy = min(yy,y - 1);
	if(x == y){
		for(int j=xx;j<=yy;++j) dp[i][x] = min(dp[i][x],dp[i-1][j] + ct(j+1,x));
		return;
	}
	int jc = xx,mid = (x+y)>>1,qwq = 1e18;
	int qaq = min(yy,mid - 1);
	for(int j=xx;j<=qaq;++j){
		if(dp[i-1][j] + ct(j+1,mid) < qwq){
			jc = j;
			qwq = dp[i-1][j] + ct(j+1,mid);
		}
	}
	dp[i][mid] = qwq;
	solve(x,mid-1,xx,jc,i);
	solve(mid+1,y,jc,yy,i);
}
signed main()
{
	freopen("u.in","r",stdin);
	freopen("u.out","w",stdout);
	n = read(),k = read();
	for(int i=1;i<=n;++i) a[i] = read();
	for(int i=1;i<=n;++i){
		int ans = 0;
		for(int j=0;j<=31;++j){
			if((a[i]>>j)&1) ans ++;
		}
		sum1[i] = sum1[i-1];
		sum2[i] = sum2[i-1];
		if(ans % 2 == 1) sum1[i] ++;
		else sum2[i] ++;
	}
	//cha bu duo le
	//
	for(int i=1;i<=n;++i) dp[0][i] = 1e17;
	for(int j=1;j<=k;++j)
		for(int i=1;i<=n;++i) dp[j][i] = 1e17;
	for(int i=1;i<=k;++i){
		solve(1,n,0,n-1,i);
	}
	//dp[i][k]
	printf("%lld\n",dp[k][n]);
}