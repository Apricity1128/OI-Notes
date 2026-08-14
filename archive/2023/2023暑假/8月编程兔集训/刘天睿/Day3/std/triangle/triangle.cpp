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

#define int long long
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
#define INF 0x3f3f3f3f3f3f3f3f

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

const int N=1005;
int n,dis[N*N],vis[N*N],id[N][N],cnt;
vector<int> ans;

struct Edge
{
	int v,w,ne;
}e[N*N*3*2];
int head[N*N],tot;

inline void add(int u,int v,int w)
{
	e[++tot]=(Edge){v,w,head[u]};
	head[u]=tot;
}

struct node
{
	int u,w;
	bool operator < (const node &x)const
	{
		return w>x.w;
	}
};

void dij()
{
	for(int i=1;i<=cnt;++i)
		dis[i]=INF,vis[i]=0;
	priority_queue<node> qu;
	qu.push((node){1,0});dis[1]=0;
	while(!qu.empty())
	{
		int u=qu.top().u;
		qu.pop();
		if(vis[u])
			continue;
		vis[u]=1;
		for(int i=head[u];i;i=e[i].ne)
		{
			int v=e[i].v;
			if(dis[v]>dis[u]+e[i].w)
			{
				dis[v]=dis[u]+e[i].w;
				qu.push((node){v,dis[v]});
			}
		}
	}
}

signed main()
{
	freopen("triangle.in","r",stdin);
	freopen("triangle.out","w",stdout);
	n=read();int sm=0;
	for(int i=1;i<=n;++i)
		for(int j=1;j<=i;++j)
			id[i][j]=++cnt;
	for(int i=1;i<n;++i)
		for(int j=1;j<=i;++j)
		{
			int w=read();sm+=w;
			add(id[i][j],id[i+1][j],w);
			add(id[i+1][j],id[i][j],w);
		}
	for(int i=1;i<n;++i)
		for(int j=1;j<=i;++j)
		{
			int w=read();sm+=w;
			add(id[i][j],id[i+1][j+1],w);
			add(id[i+1][j+1],id[i][j],w);
		}
	for(int i=1;i<n;++i)
		for(int j=1;j<=i;++j)
		{
			int w=read();sm+=w;
			add(id[i+1][j],id[i+1][j+1],w);
			add(id[i+1][j+1],id[i+1][j],w);
		}
	dij();
	write(sm-dis[cnt]);
	return 0;
}
