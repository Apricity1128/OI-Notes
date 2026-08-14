#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
const int N=5e3+10,M=1e6+10,INF=0x3f3f3f3f3f3f3f3f,mod=1e9+7;
int n,m;
vector<pii> g[N];
pii e[N];
int fa[N];
void init(){for(int i=1;i<N;i++)fa[i]=i;}
int find(int x){return x==fa[x]?x:fa[x]=find(fa[x]);}
bool ma[N][N];
bool vis[N];
bool dfs(int u){
	vis[u]=1;
	for(pii p:g[u]){
		int v=p.se;
		if(!vis[v]){
			if(!ma[u][v])return 1;
			if(dfs(v))return 1;
		}
	}
	return 0;
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int u,v;cin>>u>>v;
		g[u].pb(mp(i,v));
		g[v].pb(mp(i,u));
		e[i]=mp(u,v);
	}
	for(int i=1;i<=n;i++)sort(g[i].begin(),g[i].end());
	init();
	for(int i=1;i<=m;i++){
		int u=find(e[i].fi),v=find(e[i].se);
		if(u!=v){
			ma[e[i].fi][e[i].se]=ma[e[i].se][e[i].fi]=1;
			fa[u]=v;
		}
	}
	for(int i=1;i<=n;i++){
		memset(vis,0,sizeof(vis));
		if(dfs(i))cout<<0;
		else cout<<1;
	}
	cout<<'\n';
	for(int i=1;i<=m;i++)ma[e[i].fi][e[i].se]=ma[e[i].se][e[i].fi]=0;
	for(int i=1;i<=n;i++)g[i].clear();
}
signed main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;cin>>t;
	while(t--)solve();
	return 0;
}

