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
const int N=5050,mod=1e9+7;
int f[N][N],g[N],siz[N];
vector<int>s[N];
int tmp[N];
void dfs(int x,int fa) {
	siz[x]=1;f[x][1]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		for(int i=0;i<=siz[x];i++) {
			for(int j=0;j<=siz[y];j++) {
				tmp[i+j]=(tmp[i+j]+f[x][i]*f[y][j]%mod)%mod;
				tmp[i]=(tmp[i]+f[x][i]*f[y][j]%mod*g[j]%mod*(mod-1)%mod)%mod;
			}
		}
		for(int i=0;i<=siz[x]+siz[y];i++) {
			f[x][i]=tmp[i];tmp[i]=0;
		}
		siz[x]+=siz[y];
	}
}
signed main(){
//	fil();
	int n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	g[0]=1;
	for(int i=2;i<=n;i+=2) {
		g[i]=g[i-2]*(i-1)%mod;
	}
	dfs(1,0);
	int ans=0;
	for(int i=0;i<=n;i+=2) {
		ans=(ans+f[1][i]*g[i]%mod)%mod;
	}
	cout<<ans<<endl;
	return 0;
}

