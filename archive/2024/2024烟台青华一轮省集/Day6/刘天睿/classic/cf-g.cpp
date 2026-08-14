#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=3050;
int dp[N][N],f[N],g[N][N]; 
void work() {
	int n=read(),m=read(),mod=read();
//	dp[0][0][0]=f[0][0]=m+1;g[0][0]=m+m-1;
	memset(f,0,sizeof f);memset(g,0,sizeof g);
	memset(dp,0,sizeof dp);
	dp[0][0]=1,f[0]=1,g[0][0]=m;
	for(int i=0;i<=m;i++) dp[1][i]=1,f[1]++;
	for(int i=0;i<=m;i++) g[1][i]+=(m-i),g[1][i]%=mod,g[1][i+1]+=g[1][i];
	for(int i=2;i<=n+1;i++) {
		for(int j=0;j<=m;j++) {
			dp[i][j]=(dp[i][j]+f[i-1])%mod;
			dp[i][j]=(dp[i][j]-g[i-2][m-j]+mod)%mod;//-f[i-2]*j%mod+mod+mod)%mod;
			f[i]=(f[i]+dp[i][j])%mod;
			g[i][j]=dp[i][j]*(m-j)%mod; 
			g[i][j+1]+=g[i][j];
//			for(int l=0;l<=m;l++) dp[i][j]+=dp[i-1][l];			
//			if(i>=2) for(int l=0;l<=m;l++) dp[i][j]-=dp[i-2][l]*max(0ll,m-j-l);
		}
	}
	cout<<dp[1][m]<<endl;
	int ans=0;
	printf("%lld\n",dp[n+1][0]);
}
signed main() {
//	fil();
	int T=read();while(T--) work();
	return 0;
}

