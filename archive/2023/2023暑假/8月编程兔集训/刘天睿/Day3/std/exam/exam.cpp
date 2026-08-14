#include<iostream>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<bitset>
#include<random>
#include<cmath>
#include<ctime>
#include<queue>
#include<map>
#include<set>

#define fi first
#define se second
#define max Max
#define min Min
#define abs Abs
#define lc (x<<1)
#define rc (x<<1|1)
#define mid ((l+r)>>1)
#define pb(x) push_back(x)
#define lowbit(x) ((x)&(-(x)))
#define fan(x) ((((x)-1)^1)+1)
#define mp(x,y) make_pair(x,y)
#define clr(f,n) memset(f,0,sizeof(int)*(n))
#define cpy(f,g,n) memcpy(f,g,sizeof(int)*(n))
#define SZ(x) ((int)(x.size()))
#define INF 0x3f3f3f3f

using namespace std;

inline int read()
{
	int ans=0,f=1;
	char c=getchar();
	while(c>'9'||c<'0'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){ans=(ans<<1)+(ans<<3)+c-'0';c=getchar();}
	return ans*f;
}

inline void write(int x)
{
	if(x<0) putchar('-'),x=-x;
	if(x/10) write(x/10);
	putchar((char)(x%10)+'0');
}

template<typename T>inline T Abs(T a){return a>0?a:-a;};
template<typename T,typename TT>inline T Min(T a,TT b){return a<b?a:b;}
template<typename T,typename TT> inline T Max(T a,TT b){return a<b?b:a;}

const int N=1e6+5;
int n,m,a[N],fa[N],tg[N],dfn[N],cnt,id[N],sum,ans[N],siz[N],b_son[N],vis[N];

inline int find(int x)
{
	return fa[x]==x?x:fa[x]=find(fa[x]);
}

inline void merge(int x,int y)
{
	x=find(x);y=find(y);
	if(x==y) return;
	fa[x]=y;
}

struct DS
{
	int f[N],g[N],rs;
	inline void add(int x)
	{
		g[f[x]]--;f[x]++;g[f[x]]++;
		rs=max(rs,f[x]);
	}
	inline void del(int x)
	{
		g[f[x]]--;f[x]--;g[f[x]]++;
		if(!g[rs]) r	s--;
	}
	inline void clear()
	{
		memset(f,0,sizeof(f));
		memset(g,0,sizeof(g));
	}
}ds,Ds;

struct Edge
{
	int v,w,ne;
}e[N*2];
int head[N],tot;

inline void add(int u,int v,int w)
{
	e[++tot]=(Edge){v,w,head[u]};
	head[u]=tot;
}

struct edge
{
	int u,v,w;
}ee[N<<1];
int etot;

vector<int> hv[N],Hv;

void dfs(int u,int F)
{
	dfn[u]=++cnt;
	Hv.push_back(u);
	for(int i=head[u];i;i=e[i].ne)
	{
		int v=e[i].v;
		if(e[i].w==F)
			continue;
		if(!dfn[v])
		{
			dfs(v,e[i].w);
			tg[u]+=tg[v];
			if(tg[v]) merge(u,v);
		}
		else if(dfn[v]<dfn[u])
			tg[u]++,tg[v]--;
	}
}

int allw;

void dfs2(int u,int F)
{
	siz[u]=SZ(hv[u]);
	for(auto i:hv[u])
	{
		Ds.add(i);
		Hv.push_back(i);
	}
	for(int i=head[u];i;i=e[i].ne)
	{
		int v=e[i].v;
		if(v==F) continue;
		dfs2(v,u);siz[u]+=siz[v];
		if(siz[b_son[u]]<siz[v])
			b_son[u]=v;
	}
}

void dfs3(int u,int F,int tg)
{
	for(auto i:hv[u])
	{
		if(tg==0) ds.add(i),Ds.del(i);
		if(tg==1) ds.del(i),Ds.add(i);
	}
	for(int i=head[u];i;i=e[i].ne)
	{
		int v=e[i].v;
		if(v==F) continue;
		dfs3(v,u,tg);
	}
}

void dfs4(int u,int F)
{
	vis[u]=1;
	for(int i=head[u];i;i=e[i].ne)
	{
		int v=e[i].v;
		if(v==F) continue;
		if(v==b_son[u]) continue;
		dfs4(v,u);ans[e[i].w]=ds.rs+Ds.rs-allw;
		dfs3(v,u,1);
	}
	for(int i=head[u];i;i=e[i].ne)
	{
		int v=e[i].v;
		if(v!=b_son[u]) continue;
		dfs4(v,u);ans[e[i].w]+=ds.rs+Ds.rs-allw;
	}
	for(int i=head[u];i;i=e[i].ne)
	{
		int v=e[i].v;
		if(v==F) continue;
		if(v==b_son[u]) continue;
		dfs3(v,u,0);
	}
	for(auto i:hv[u])
		ds.add(i),Ds.del(i);
}

signed main()
{
	freopen("exam.in","r",stdin);
	freopen("exam.out","w",stdout);
	n=read();m=read();
	for(int i=1;i<=n;++i)
		a[i]=read(),fa[i]=i;
	for(int i=1;i<=m;++i)
	{
		int u=read(),v=read();
		if(u==v) continue;
		add(u,v,i);add(v,u,i);
	}
	for(int i=1;i<=n;++i)
		if(!dfn[i])
		{
			dfs(i,0);
			for(auto j:Hv) ds.add(a[j]);
			ans[0]+=ds.rs;
			for(auto j:Hv) ds.del(a[j]);
			Hv.clear();
		}
	for(int i=1;i<=n;++i)
		if(find(i)==i) id[i]=++sum;
	for(int i=1;i<=n;++i)
	{
		id[i]=id[find(i)];
		hv[id[i]].push_back(a[i]);
	}
	for(int u=1;u<=n;++u)
		for(int i=head[u];i;i=e[i].ne)
		{
			int v=e[i].v;
			if(id[u]==id[v]) continue;
			ee[++etot]=(edge){id[u],id[v],e[i].w};
		}
	for(int i=1;i<=n;++i)
		head[i]=0;tot=0;
	for(int i=1;i<=etot;++i)
		add(ee[i].u,ee[i].v,ee[i].w);
	for(int i=1;i<=n;++i)
		if(!vis[i])
		{
			dfs2(i,0);
			allw=Ds.rs;
			dfs4(i,0);
			for(auto j:Hv)
				ds.del(j);
			Hv.clear();
		}
	for(int i=1;i<=m;++i)
		write(ans[0]+ans[i]),putchar(' ');
	return 0;
}
