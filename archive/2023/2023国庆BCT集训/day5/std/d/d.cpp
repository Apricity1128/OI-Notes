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
const int maxn = 503;
int f[maxn][1003][11];//leng que shi jian
int n,a[maxn],b[maxn];
signed main()
{
	//f[i][j][k]第i个小兵还剩下j滴血，一技能冷却时间还有k秒的最小时间
	freopen("d.in","r",stdin);
	freopen("d.out","w",stdout);
	int t = read();
	while(t != 0){
		--t;
	n = read();
	for(int i=1;i<=n;++i){
		a[i] = read(),b[i] = read();
		a[i] += 99;
		a[i]/=100;
	}
	for(int i=0;i<=n+1;++i)
		for(int j=0;j<=1000;++j)
			for(int k=0;k<=10;++k) f[i][j][k] = 1e15;
	f[1][a[1]][0] = 0;
	for(int i=1;i<=n;++i){
		for(int j=a[i];j>0;--j){
			for(int jj=1;jj<=4;++jj){	
				int x1;		
				for(int ii=0;ii<=10;++ii){
					int x2 = max(ii-jj,0ll);
					x1 = max(j - jj * (jj+1)/2,0ll);
					f[i][x1][x2] = min(f[i][x1][x2],f[i][j][ii] + jj);
				}
				x1 = max(j - 15,0ll);
				f[i][x1][10] = min(f[i][x1][10],f[i][j][0]);
			}
			//f[i][j][0] = min(f[i][j][0],f[i][j+1][0]);
		}
		for(int ii=0;ii<=10;++ii) f[i+1][a[i+1]][ii] = f[i][0][ii];
	}
	int ans = 1e18;
	for(int i=0;i<=10;++i)
	{
	//	printf("%lld ",f[n][0][i]);
		ans = min(ans,f[n][0][i]);
	}
	printf("%lld\n",ans);
	}
}