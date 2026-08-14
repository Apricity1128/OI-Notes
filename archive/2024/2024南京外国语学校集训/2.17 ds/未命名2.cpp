#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
namespace IO {
const int MAXSIZE = 1 << 20;
char buf[MAXSIZE], *p1, *p2;
#define gc()                                                               \
  (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, MAXSIZE, stdin), p1 == p2) \
       ? EOF                                                               \
       : *p1++)

int read() {
  int x = 0, f = 1;
  char c = gc();
  while (!isdigit(c)) {
    if (c == '-') f = -1;
    c = gc();
  }
  while (isdigit(c)) x = x * 10 + (c ^ 48), c = gc();
  return x * f;
}

char pbuf[1 << 20], *pp = pbuf;

void push(const char &c) {
  if (pp - pbuf == 1 << 20) fwrite(pbuf, 1, 1 << 20, stdout), pp = pbuf;
  *pp++ = c;
}

void write(int x) {
  static int sta[35];
  int top = 0;
  do {
    sta[top++] = x % 10, x /= 10;
  } while (x);
  while (top) push(sta[--top] + '0');
  push('\n');
}
} 
using namespace IO;
using namespace std;

void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}

const int N=1e5+500;
struct node{
	int v,w;
};
vector<node>s[N];
int fa[N],siz[N],son[N],dep[N];
int id[N];
int n; 
int dd[N];
namespace bit{
	int t[N];	
	#define lowbit(x) (x&-x)
	void upd(int x,int k) {
		while(x<=n) {
			t[x]+=k;
			x+=lowbit(x);
		}
	}
	int query(int x) {
		int ans=0;
		while(x) {
			ans+=t[x];
			x-=lowbit(x);
		}
		return ans;
	}
	void update(int a,int b,int k) {
		upd(a,k);upd(b+1,-k);
	}
}
int d(int x) {
	return bit::query(id[x]);
}
void dfs1(int x,int f){
	fa[x]=f,siz[x]=1,dep[x]=dep[f]+1;
	int maxson=-1;
	for(node y:s[x]) {
		if(y.v==f) continue;
		dd[y.v]=dd[x]+y.w;
		dfs1(y.v,x);
		siz[x]+=siz[y.v];
		if(siz[y.v]>maxson) maxson=siz[y.v],son[x]=y.v;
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
	for(auto y:s[x]) {
		if(y.v==fa[x]||y.v==son[x]) continue;
		dfs2(y.v,y.v);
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
int dis(int x,int y) {
	if(!x||!y) return 0;
	return d(x)+d(y)-2*d(lca(x,y));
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
	void push_up(int p) {
		pii v[7]={t[ls(p)],t[rs(p)],{t[ls(p)].fi,t[rs(p)].fi},{t[ls(p)].fi,t[rs(p)].se},{t[ls(p)].se,t[rs(p)].fi},{t[ls(p)].se,t[rs(p)].se}};
		sort(v,v+6,cmp);
		t[p]=v[0];
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k) {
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
	int u,v,w;
}b[N];
signed main(){
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	cin>>n;
	int q,w;
	cin>>q>>w;
	for(int i=1;i<n;i++) {
		int u,v,k;
		cin>>u>>v>>k;
		b[i]=bian{u,v,k};
		s[u].push_back(node{v,k});
		s[v].push_back(node{u,k});
	}
	dfs1(1,0);
	dfs2(1,1);
	for(int i=1;i<=n;i++) bit::update(id[i],id[i],dd[i]); 
	seg::build(1,1,n);
	int las=0;
	for(int i=1;i<=q;i++) {
		int d,e;cin>>d>>e;
		d= ((d+las)%(n-1))+1;
		e= ((e+las)%w);
		if(dep[b[d].u]>dep[b[d].v]) swap(b[d].u,b[d].v);
		int u=b[d].u,v=b[d].v;
		int delta=e-b[d].w;
		b[d].w=e;
		bit::update(id[v],id[v]+siz[v]-1,delta);
		seg::update(1,1,n,id[v],id[v]+siz[v]-1,1);
		las=dis(seg::t[1].first,seg::t[1].second);
		cout<<las<<endl;
	}
	//fil();
	return 0;
}
