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
	freopen("brother.in","r",stdin);
	freopen("brother.out","w",stdout);
}
const int N=5e5+500;
char s[N];vector<int>g[N];
int binom(int a,int b) {
	return a*(a-1)/2;
}
int vis[N],tag[N];int tot,n;
void dfs(int x,int fa) {
	vis[x]=1;
	if(tag[x]==1) return ;
	tot++; 
	for(int y:g[x]) {
		if(y==fa) continue;
		dfs(y,x);
	}
}
signed main(){
//	fil();
	n=read();
	scanf("%s",s+1);
	for(int i=1;i<n;i++) {
		int u=read(),v=read();g[u].push_back(v);g[v].push_back(u);
	}
	
	int ans=binom(n,2);
	for(int i=1;i<=n;i++) if(s[i]=='a') tag[i]=1;
	for(int i=1;i<=n;i++) {
		if(!vis[i]) dfs(i,0),ans-=binom(tot,2),tot=0;
	}
	
	for(int i=1;i<=n;i++) tag[i]=vis[i]=0;
	for(int i=1;i<=n;i++) if(s[i]=='b') tag[i]=1;
	for(int i=1;i<=n;i++) {
		if(!vis[i]) dfs(i,0),ans-=binom(tot,2),tot=0;
	}
	for(int i=1;i<=n;i++) tag[i]=vis[i]=0;
	for(int i=1;i<=n;i++) if(s[i]=='c') tag[i]=1;
	for(int i=1;i<=n;i++) {
		if(!vis[i]) dfs(i,0),ans-=binom(tot,2),tot=0;
	}

	for(int i=1;i<=n;i++) tag[i]=vis[i]=0;
	for(int i=1;i<=n;i++) if(s[i]=='a'||s[i]=='b') tag[i]=1;
	for(int i=1;i<=n;i++) {
		if(!vis[i]) dfs(i,0),ans+=binom(tot,2),tot=0;
	}
	
	for(int i=1;i<=n;i++) tag[i]=vis[i]=0;
	for(int i=1;i<=n;i++) if(s[i]=='a'||s[i]=='c') tag[i]=1;
	for(int i=1;i<=n;i++) {
		if(!vis[i]) dfs(i,0),ans+=binom(tot,2),tot=0;
	}
	for(int i=1;i<=n;i++) tag[i]=vis[i]=0;
	for(int i=1;i<=n;i++) if(s[i]=='b'||s[i]=='c') tag[i]=1;
	for(int i=1;i<=n;i++) {
		if(!vis[i]) dfs(i,0),ans+=binom(tot,2),tot=0;
	}
	
	cout<<ans%(998244353)<<"\n";
	return 0;
}
