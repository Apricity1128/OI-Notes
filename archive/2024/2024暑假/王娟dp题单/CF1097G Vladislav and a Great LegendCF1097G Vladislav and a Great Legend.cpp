#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int mod=1e9+7,N=1e5+50,K=210;
int n,k;
int up[N],f[N][K],g[N][K],ans[N],brace[K][K];
vector<int>s[N];
void dfs(int x,int fa) {
	up[x]=1;
	f[x][0]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		int nup=min(up[x]+up[y],k);
		for(int i=0;i<=up[x];i++) {
			for(int j=0;j<=up[y]&&i+j<=nup;j++) {
				if(j==0) g[x][i+j]=(g[x][i+j]+f[x][i]*(f[y][j])%mod)%mod;
				else g[x][i+j]=(g[x][i+j]+f[x][i]*(f[y][j]+f[y][j-1])%mod)%mod;				
			}
		}
		for(int i=0;i<=nup;i++) {
			(ans[i]+=g[x][i])%=mod;
		}
		g[x][0]=(g[x][0]+f[y][0])%mod;
		for(int i=1;i<=up[y];i++) {
			g[x][i]=(g[x][i]+(f[y][i]+f[y][i-1])%mod)%mod;
		}
		for(int i=0;i<=nup;i++) (f[x][i]+=g[x][i])%=mod,g[x][i]=0;
		up[x]=nup;
	}
}
signed main(){
//	fil();
	n=read(),k=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u); 
	}
	dfs(1,0);
	brace[0][0]=1;
	for(int i=1;i<=k;i++) {
		for(int j=1;j<=i;j++) {
			brace[i][j]=(brace[i][j]+brace[i-1][j]*j%mod+brace[i-1][j-1])%mod;
		}
	}
	int fac=1,res=0;
	for(int i=1;i<=k;i++) {
		fac=fac*i%mod;
		res=(res+fac*brace[k][i]%mod*ans[i]%mod)%mod;
	}
	cout<<res<<endl;
	return 0;
}

