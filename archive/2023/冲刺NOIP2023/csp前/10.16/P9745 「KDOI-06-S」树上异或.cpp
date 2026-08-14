#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("P9745_22.in","r",stdin);
//	freopen("array.out","w",stdout);
}
int n;const int N=5e5+500,M=61,mod=998244353;
vector<int>s[N];
int f[N],g[N][M][2],w[N];
void dfs(int x,int fa) {
	for(int i=0;i<=60;i++) g[x][i][w[x]>>i&1]=1;//cout<<((w[x]>>i)&1)<<endl;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs(y,x);
		for(int j=0;j<=60;j++) {
			int t0=g[x][j][0],t1=g[x][j][1]; 	
			g[x][j][0]=(t0%mod*(g[y][j][0]%mod+f[y]%mod)%mod+t1*(g[y][j][1])%mod)%mod;
			g[x][j][1]=(t1%mod*(g[y][j][0]%mod+f[y]%mod)%mod+t0*(g[y][j][1])%mod)%mod;
		}
	}
	
	for(int i=0;i<=60;i++) f[x]=(f[x]%mod+(1LL<<i)%mod*g[x][i][1]%mod)%mod;//cout<<g[x][i][1];//g[x][i][w[x]>>i&1]=1;
}
signed main(){
//	fil();
	cout<<(1ll<<62ll);
	return 0;
}
