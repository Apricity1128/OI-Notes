#include<iostream>
#include<cstdio>
#include<algorithm>
#define int long long
using namespace std;
const int N=100005;
int n,a[N],head[N],tot,ans;
struct edge{
	int v,nxt;
	bool vis;
}e[N<<1];
void add(int u,int v)
{
	e[++tot].v=v;
	e[tot].nxt=head[u];
	head[u]=tot;
}
int siz[N],dep[N],weight[N][2],deg[N];
void dfs1(int u,int fath)
{
	weight[u][0]=a[u];
	siz[u]=1,dep[u]=dep[fath]+1;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v==fath)continue;
		deg[u]++,deg[v]++;
		dfs1(v,u);siz[u]+=siz[v];
		weight[u][0]=max(weight[u][0],weight[v][0]);
	}
}
void dfs2(int u,int fath,int tmp)
{
	tmp=max(tmp,a[u]);
	int fir=0,sec=0;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v==fath)continue;
		int wei=weight[v][0];
		if(fir==0)fir=wei;
		else if(sec==0){
			if(fir>wei)sec=wei;
			else sec=fir,fir=wei;
		}else{
			if(fir<wei)sec=fir,fir=wei;
			else if(sec<wei)sec=wei;
		}
	}
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v==fath)continue;
		if(weight[v][0]==fir)weight[v][1]=max(sec,tmp);
		else weight[v][1]=max(fir,tmp);
		dfs2(v,u,weight[v][1]);
	}
}
bool bijiao(int a,int b){return a>b;}
pair<int,int> g[N];
bool _1,_2=true,_3=true;int b[N];
struct node{int id,val;}w[N];
bool cmp(node a,node b){return a.val>b.val;}
int calc_max(int u,int fa,int rt,int nrt){
	int mx=a[u];
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].v;
		if(e[i].vis)continue;
		if(u==rt&&v==nrt){
			e[i].vis=true;
			continue;
		}if(v==fa)continue;
		mx=max(mx,calc_max(v,u,rt,nrt));
	}return mx;
}
struct SegmentTree{
	int tr[N<<2];
	void build(int p,int pl,int pr){
		if(pl==pr){tr[p]=a[pl];return;}
		int mid=(pl+pr)>>1;
		build(p*2,pl,mid);build(p*2+1,mid+1,pr);
		tr[p]=max(tr[p*2],tr[p*2+1]);
	}int query(int p,int pl,int pr,int L,int R){
		if(L<=pl&&pr<=R)return tr[p];
		int mid=(pl+pr)>>1,ret=0;
		if(L<=mid)ret=max(ret,query(p*2,pl,mid,L,R));
		if(R>mid)ret=max(ret,query(p*2+1,mid+1,pr,L,R));
		return ret;
	}
}SEG;
inline int mian(){
	if(_1){
		for(int i=1;i<n;i++)b[i]=i;ans=9e18;
		do{
			int res=0;
			for(int i=1;i<n;i++){
				int u=g[b[i]].first,v=g[b[i]].second;
				int mx1=calc_max(u,0,u,v);
				int mx2=calc_max(v,0,v,u);
				res+=mx1+mx2;
			}ans=min(ans,res);
			for(int i=1;i<=tot;i++)e[i].vis=false;
		}while(next_permutation(b+1,b+n));
		cout<<ans<<"\n";
		return 1;
	}if(_2){
		for(int i=1;i<=n;i++)b[i]=a[i];
		sort(b+1,b+1+n,bijiao);
		if(a[1]==b[1]){
			for(int i=2;i<=n;i++)ans+=b[i];
			ans+=b[1]*(n-1);
			cout<<ans<<"\n";
		}else{
			for(int i=1;i<=n;i++){
				if(a[1]==b[i])continue;
				ans+=b[i]+b[i+1];
			}cout<<ans<<"\n";
		}return 1;
	}return 0;
}
signed main()
{
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;  if(n<=9)_1=true;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<n;i++)
	{
		int u,v;cin>>u>>v;
		add(u,v);add(v,u);
		g[i].first=u,g[i].second=v;
		if(u!=1||v!=i+1)_2=false;
		if(u!=i||v!=i+1)_3=false;
	}
	if(mian())return 0;
	for(int i=1;i<=n;i++)w[i].id=i,w[i].val=a[i];
	sort(w+1,w+1+n,cmp);
	dfs1(1,0);dfs2(1,0,0);
	for(int at=1;at<=n;at++)
	{
		int u=w[at].id,val=w[at].val;
		for(int i=head[u];i;i=e[i].nxt)
		{
			if(!deg[u])break;
			if(e[i].vis)continue;
			int v=e[i].v;
			e[i].vis=true,deg[u]--,deg[v]--;
			if(dep[u]>dep[v])ans+=weight[u][0]+weight[u][1];
			else ans+=weight[v][0]+weight[v][1];
		}
	}
	cout<<ans<<"\n";
	return 0;
}
/*
6 
6 9 2 2 5 7
2 3
6 5
6 4
6 1
2 4
*/
