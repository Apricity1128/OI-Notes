#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("jump.in","r",stdin);
	freopen("jump.out","w",stdout);
}
const int N=5500;
char st[N];
bool vis[N];
const int mod=1e9+7;
vector<int>s[N];
int ans=0,n;
void dfs(int x,int dep) {
	if(dep==n) {
		ans++;
		return ;
	}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(vis[y]) continue;
		vis[y]=1;
		dfs(y,dep+1);
		vis[y]=0;
	}
}
int f[N][N],g[N][N];
int jc[N];
signed main(){
	//dp[i][j]=dp[i-1][j]*j+dp[i-1][j-1]
	//dp[i][j]=dp[i-1][j]*j+dp[i-1][j+1]*(j+1)*j
	//st[i]=='L'  g[i][j]=g[i+1][j-1]+dp[i+1][j]*j
	//st[i]=='R' g[i][j]=g[i+1][j]*j+g[i+1][j+1]*(j+1)*j
//	fil();
	n=read();
	scanf("%s",st+1);
	if(n==1) {
		cout<<1;
		return 0;
	}
	f[0][0]=1;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=i;j++) {
			if(st[i]=='L') f[i][j]=(f[i-1][j]*j%mod+f[i-1][j+1]*(j+1)%mod*j%mod)%mod;
			else f[i][j]=f[i-1][j]*j%mod+f[i-1][j-1]%mod;
			f[i][j]%=mod;
		}	
	}
	g[n+1][0]=1;
	for(int i=n;i>=1;i--) {
		for(int j=1;j<=n-i+1;j++) {
			if(st[i]=='L') g[i][j]=(g[i+1][j-1]+g[i+1][j]*j%mod)%mod;
			else g[i][j]=(g[i+1][j]*j%mod+g[i+1][j+1]*(j+1)%mod*j%mod)%mod;
			cout<<g[i][j] <<" "; 
		}
		cout<<endl;
	}
	jc[0]=1;
	for(int i=1;i<=n;i++) {
		jc[i]=jc[i-1]*i%mod;
	}
	for(int i=1;i<=n;i++) {
		int ans=0;
		for(int j=1;j<=n;j++)  {
			ans+=(f[i-1][j]*g[i+1][j]%mod*jc[j]%mod*jc[j]%mod*2%mod)%mod;
			ans%=mod;
			ans+=(f[i-1][j-1]*g[i+1][j]%mod*jc[j-1]%mod*jc[j]%mod%mod);
			ans%=mod;
			ans+=(f[i-1][j]*g[i+1][j-1]%mod*jc[j-1]%mod*jc[j]%mod)%mod;
			ans%=mod;
		}
		cout<<ans<<" ";
	}
	return 0;
}
/*
15
RLRRRLRLRRRLRLL
*/
