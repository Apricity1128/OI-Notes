#include<iostream>
#include<algorithm>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
inline ll read(){
	char c=getchar();ll h=0,tag=1;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1ll)+(h<<3ll)+(c^48),c=getchar();
	return h;
}
const int N=1e5+500;
struct node{
	int to;
	ll w;
	int nxt;
}e[N*2];
int tot=1;
int head[N];
void add(int u,int v,ll w) {
	e[++tot].to=v,e[tot].w=w;
	e[tot].nxt=head[u],head[u]=tot;
}
int fa[N],siz[N],son[N],dep[N];
int id[N];
ll n; 
ll dd[N];
namespace bit{
	ll t[N];	
	#define lowbit(x) (x&-x)
	void upd(int x,ll k) {
		while(x<=n) {
			t[x]+=k;
			x+=lowbit(x);
		}
	}
	ll query(int x) {
		ll ans=0;
		while(x) {
			ans+=t[x];
			x-=lowbit(x);
		}
		return ans;
	}
	void update(int a,int b,ll k) {
		upd(a,k);upd(b+1,-k);
	}
}
#define d(x) (bit::query(id[x]))
void dfs1(int x,int f){
	fa[x]=f,siz[x]=1,dep[x]=dep[f]+1;
	int maxson=-1;
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].to;
		ll w=e[i].w;
		if(y==f) continue;
		dd[y]=dd[x]+w;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) maxson=siz[y],son[x]=y;
	}
} 
int top[N],dfn[N];
int cnt;
void dfs2(int x,int topf) {
	id[x]=++cnt;
	dfn[cnt]=x;
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].to==fa[x]||e[i].to==son[x]) continue;
		dfs2(e[i].to,e[i].to);
	}
}
int lca(int x,int y){
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=fa[top[x]];
	} 
	if(dep[x]>dep[y]) return y;
	return x;
}
inline ll dis(int x,int y) {
	if(!x||!y) return 0ll;
	return d(x)+d(y)-2ll*d(lca(x,y));
}
namespace seg{
	#define pii pair<int,int>
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	#define fi first
	#define se second
	pii t[N*4];
	bool cmp(pii a,pii b) {
		return dis(a.fi,a.se)>dis(b.fi,b.se);
	}
	inline void push_up(int p) {
		pii v[6]={t[ls(p)],t[rs(p)],{t[ls(p)].fi,t[rs(p)].fi},{t[ls(p)].fi,t[rs(p)].se},{t[ls(p)].se,t[rs(p)].fi},{t[ls(p)].se,t[rs(p)].se}};
		ll e[6];for(int i=0;i<6;i++)  e[i]=dis(v[i].fi,v[i].se);
		t[p]={v[max_element(e,e+6)-e]};
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,ll k) {
		if((nl<=l&&r<=nr)) {
			return ;
		}
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	void build(int p,int l,int r) {
		if(l==r) {
			t[p].fi=dfn[l];
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
	}
} 
struct bian{
	int u,v;
	ll w;
}b[N];
int main(){
	n=read();
	ll q=read(),w=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		ll k=read();
		b[i]=bian{u,v,k};add(u,v,k);add(v,u,k);
	}
	dfs1(1,0);
	dfs2(1,1);
	for(int i=1;i<=n;i++) bit::update(id[i],id[i],dd[i]); 
	seg::build(1,1,n);
	ll las=0;
	for(int i=1;i<=q;i++) {
		ll d=read(),e=read();
		d= ((d+las)%(n-1))+1;
		e= ((e+las)%w);
		if(dep[b[d].u]>dep[b[d].v]) swap(b[d].u,b[d].v);
		int u=b[d].u,v=b[d].v;
		ll delta=e-b[d].w;
		b[d].w=e;
		bit::update(id[v],id[v]+siz[v]-1,delta);
		seg::update(1,1,n,id[v],id[v]+siz[v]-1,1);
		las=dis(seg::t[1].first,seg::t[1].second);
		printf("%lld\n",las);
	}
	//fil();
	return 0;
}
