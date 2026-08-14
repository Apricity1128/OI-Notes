#include<iostream>
#include<cstdlib>
#include<cstdio>
#include<vector>
#include<map>
#include<algorithm>
using namespace std;
const int N=200005;
int n,m,fa[N];
int getf(int x){return fa[x]==x?x:fa[x]=getf(fa[x]);}
struct edge{
	int u,v,w;
}e[N];
bool cmp(edge a,edge b){return a.w<b.w;}
vector<pair<int,int> > G[N];
map<pair<int,int>,bool> mp;
bool cmpp(pair<int,int> a,pair<int,int> b)
{
	return a.first<b.first;
}
bool vis[N],ans[N];
void dfs(int u,int rt)
{
	vis[u]=true;
	for(int i=0;i<G[u].size();i++)
	{
		int v=G[u][i].second,w=G[u][i].first;
		if(vis[v])continue;
		if(mp.find(make_pair(min(u,v),max(u,v)))==mp.end())
		{
			ans[rt]=false;
			exit(0);
		}
		dfs(v,rt);
	}
}
int main()
{
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0); 
	int T;cin>>T;
	while(T--)
	{
		cin>>n>>m;
		mp.clear();
		for(int i=1;i<=n;i++)G[i].clear();
		for(int i=1;i<=n;i++)vis[i]=false,ans[i]=true;
		for(int i=1;i<=m;i++)
		{
			int u,v,w; cin>>u>>v>>w;
			e[i].u=u,e[i].v=v,e[i].w=w;
			G[u].push_back(make_pair(w,v));
			G[v].push_back(make_pair(w,u));
		}
		for(int i=1;i<=n;i++)fa[i]=i;
		for(int i=1;i<=n;i++)sort(G[i].begin(),G[i].end(),cmpp);
		sort(e+1,e+1+m,cmp);
		for(int i=1;i<=m;i++)
		{
			int u=e[i].u,v=e[i].v,w=e[i].w;
			int fu=getf(u),fv=getf(v);
			if(fu==fv)continue;
			mp[make_pair(min(u,v),max(u,v))]=true;
		}
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=n;j++)vis[j]=false;
			dfs(i,i);
		}
		for(int i=1;i<=n;i++)cout<<ans[i];
		cout<<"\n";
	}
	return 0;
}
