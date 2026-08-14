#include<cstdio>
#include<iostream>
#include<stack>
#define ll long long
using namespace std;
const int N=2e5+100;
struct edge {
	int u,v,nxt;
} e[2*N];
struct M {
	int x,y;
} mm[N];
int n,m,q,cnt;
int h[N],c[N],fa[N][35],dep[N],vis[N],op[N];
void add(int u,int v) {
	e[++cnt].u=u;
	e[cnt].v=v;
	e[cnt].nxt=h[u];
	h[u]=cnt;
}
void work(int w) {
	int x=mm[w].x,y=mm[w].y;
	if(x==y){
		op[x]=1;
		return ;
	}
	if(dep[x]<dep[y]) swap(x,y);
	while(dep[x]>dep[y]) {
		add(x,fa[x][0]);
		add(fa[x][0],x);
		op[x]=1;
		op[fa[x][0]]=1;
		x=fa[x][0];
	}
	while(x!=y) {
		add(x,fa[x][0]);
		add(fa[x][0],x);
		add(y,fa[y][0]);
		add(fa[y][0],y);
		op[x]=1;
		op[fa[x][0]]=1;
		op[y]=1;
		op[fa[y][0]]=1;
		x=fa[x][0];
		y=fa[y][0];
	}
}
void dfs(int u) {
	for(int i=h[u]; i!=0; i=e[i].nxt) {
		int v=e[i].v;
		if(fa[u][0]==v) continue ;
		fa[v][0]=u;
		dep[v]=dep[u]+1;
		dfs(v);
	}
}
void dfs1(int u) {
	vis[u]=1;
	for(int i=h[u]; i!=0; i=e[i].nxt) {
		int v=e[i].v;
		if(vis[v]) continue ;
		dfs1(v);
	}
}
int main() {
//	freopen("miquella.in","r",stdin);
//	freopen("miquella.out","w",stdout);
	cin>>n>>m>>q;
	int u,v;
	for(int i=1; i<n; i++) {
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	dep[1]=1;
	dfs(1);
	for(int i=1; i<=m; i++)
		cin>>mm[i].x>>mm[i].y;
	int l,r;
	while(q--) {
		int ans=0;
		for(int i=0; i<=cnt; i++)
			e[i].nxt=e[i].u=e[i].v=0;
		cnt=0;
		for(int i=1; i<=n; i++)
			h[i]=vis[i]=op[i]=0;
		cin>>l>>r;
		for(int i=l; i<=r; i++) {
			work(i);
		}
		for(int i=1;i<=n;i++){
			if(op[i]&&vis[i]==0){
				ans++;
				dfs1(i);
			}
		}
		cout<<ans<<endl;
	}
	return 0;
}
