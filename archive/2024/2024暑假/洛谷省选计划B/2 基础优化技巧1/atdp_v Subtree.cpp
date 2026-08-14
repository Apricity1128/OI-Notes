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
int n,m;
#define mod m
const int N=2e5+50;
int f[N],g[N];
vector<int>s[N],suf[N],pre[N];
void dfs(int x,int fa) {
	f[x]=1;
	int res=1;
	for(int i=0;i<s[x].size();i++) {
		pre[x].push_back(1),suf[x].push_back(i);
		int y=s[x][i]; if(y==fa) continue;
		pre[x][i]=(res);
		dfs(y,x);
		f[x]=f[x]*(1+f[y])%mod;
		res*=(f[y]+1);res%=mod;
	}
	res=1;
	for(int i=s[x].size()-1;i>=0;i--) {
		int y=s[x][i]; if(y==fa) continue;
		suf[x][i]=(res);
		res*=(f[y]+1);
		res%=mod; 
	}
}
void dfs2(int x,int fa) {
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		g[y]=g[x]*(pre[x][i]*suf[x][i]%mod)%mod+1;
		dfs2(y,x);
	}
}
signed main(){
	//fil();
	n=read(),m=1e9+7;
	for(int i=2;i<=n;i++) {
		int u=read(),v=i;
		s[u].push_back(v);s[v].push_back(u);
	}	
	dfs(1,0);
	g[1]=1;
	dfs2(1,0);
	for(int i=1;i<=n;i++) {
		printf("%lld ",f[i]*g[i]%mod);
	} 
	return 0;
}

