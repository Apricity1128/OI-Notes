#include<bits/stdc++.h>
#define For(i,a,b) for(int i=(a);i<=(b);++i)
#define Rep(i,a,b) for(int i=(a);i>=(b);--i)
using namespace std;
const int maxn=1024;
int T,n,m,a[maxn][maxn],f[maxn][maxn],g[maxn][maxn];
int main()
{
	freopen("paper7.in","r",stdin);

	cin>>T;
	while(T--)
	{
		cin>>n>>m;
		For(i,1,n)
			For(j,1,m)
				cin>>a[i][j];
		if((n+m-1)&1) //特判
		{
			puts("NO");
			continue;
		}
		int h=(n+m-1)/2;
		f[1][1]=(a[1][1]==1?1:0);
		For(i,1,n)
			For(j,1,m)
				f[i][j]=max(f[i][j-1],f[i-1][j])+(a[i][j]==1?1:0); //f求最大值
		For(i,2,n) g[i][0]=0x3f3f3f3f;
		For(j,2,m) g[0][j]=0x3f3f3f3f; //因为要取min值，故先初始化
		For(i,1,n)
			For(j,1,m)
				g[i][j]=min(g[i][j-1],g[i-1][j])+(a[i][j]==1?a[i][j]:0); //g求最小值
		if(g[n][m]<=h&&h<=f[n][m]) puts("YES");
		else puts("NO");
	}
	return 0;
}
