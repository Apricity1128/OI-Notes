#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
#define ll long long
#define il inline
#define N 200005
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') {f=-1;} c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
int n,m;
vector<int> g[N];
int U[N*5],V[N*5];
namespace sub_jihuanshu {
	int fa[N],vis[N],type[N];
	int tag[N*5],maxn,ans[N];
	il int findf(int x) {return x==fa[x]?x:fa[x]=findf(fa[x]);}
	il bool dfs(int u,int f) {
		vis[u]=1;
		for(auto v:g[u]) {
			if(v==f) continue;
			if(vis[v]) return 1;
			if(dfs(v,u)) return 1; 
		}
		vis[u]=0;return 0;
	}
	il void dfs2(int u,int f,int tmp) {
		type[u]=tmp;
		for(auto v:g[u]) {
			if(v==f||vis[v]) continue;
			dfs2(v,u,tmp);
		}
	}
	il void clean() {
		for(int i=1;i<=n;i++) fa[i]=vis[i]=type[i]=ans[i]=0;
		for(int i=1;i<=m;i++) tag[i]=0;
	}
	il void solve() {
		for(int i=1;i<=n;i++) fa[i]=i;
		for(int i=1;i<=m;i++) {
			int u=findf(U[i]),v=findf(V[i]);
			if(u!=v) fa[u]=v;
			else tag[i]=1,maxn=i;
		}
		dfs(1,0);
		for(int i=1;i<=n;i++) {
			if(!vis[i]) continue;
			dfs2(i,0,i);
		}
		for(int i=1;i<=m;i++) {
			if(!vis[U[i]]||!vis[V[i]]) continue;
			if(i==maxn) ans[type[U[i]]]=ans[type[V[i]]]=1;
		}
		for(int i=1;i<=n;i++) printf("%d",ans[type[i]]);putchar('\n');
		clean();
	}
}
il void clean() {
	for(int i=1;i<=n;i++) g[i].clear();
	for(int i=1;i<=m;i++) U[i]=V[i]=0;
}
il void mian() {
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		U[i]=read(),V[i]=read();
		g[U[i]].push_back(V[i]),g[V[i]].push_back(U[i]);
	}
	if(n==m) sub_jihuanshu::solve();
	else {
		for(int i=1;i<=n;i++) putchar('1');putchar('\n');
		return;
	}
}
int main() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout); 
	int t=read();
	while(t--) {
		mian();
		clean();
	}
	return 0;
}

