#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
int read() {
	char c=getchar();
	int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("P6329_1.in","r",stdin);
//	freopen("data.out","w",stdout);
}
const int N=2e5+500;
vector<int>s[N];
int dep[N],siz[N],top[N],f[N],son[N];
struct seg {
	struct tree {
		int val;
		int ls,rs;
	} t[N*40];
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
#define mid (l+r>>1)
	inline void push_up(int p) {
		t[p].val=t[ls(p)].val+t[rs(p)].val;
	}
	int cnt=0;
	void update(int &p,int l,int r,int x,int k) {
		if(!p) p=++cnt;
		if(l==r) {
			t[p].val+=k;
			return ;
		}
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p].val;
		}
		int res=0;
		if(nl<=mid)  res+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) res+=query(rs(p),mid+1,r,nl,nr);
		return res;
	}
} t1,t2;
void dfs1(int x,int fa) {
//	cout<<x<<endl;
	dep[x]=dep[fa]+1,siz[x]=1;
	f[x]=fa;
	int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
		if(maxson<siz[y]) maxson=siz[y],son[x]=y;
		siz[x]+=siz[y];
	}
}

void dfs2(int x,int topf) {
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int y:s[x]) {
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
int vis[N],_rt,ms[N];
void getsiz(int x,int fa,int tot) {
	siz[x]=1,ms[x]=0; //
	for(int y:s[x]) {
		if(y==fa||vis[y]) continue;
		getsiz(y,x,tot);
		siz[x]+=siz[y];
		ms[x]=max(ms[x],siz[y]);
	}
	ms[x]=max(ms[x],tot-siz[x]);
	if(ms[x]<ms[_rt]) _rt=x;
}
int _fa[N];
int n,m;
void treediv(int x,int tot) {
	vis[x]=1;
	for(int y:s[x]) {
		if(vis[y]) continue;
		_rt=0;
		int stot=siz[x];
		if(siz[y]>=siz[x]) {
			stot=(tot-siz[x]);
		}
		getsiz(y,x,stot),_fa[_rt]=x,treediv(_rt,stot);
	}
}
inline int lca(int x,int y) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
inline int getdis(int x,int y) {
	return dep[x]+dep[y]-dep[lca(x,y)]*2;
}
int rt1[N],rt2[N];
//void upd(int x,int k) {
//	int st=x;
//	while(x) {
//		t1.update(rt1[x],0,n,getdis(x,st),k);
//		if(_fa[x]) t2.update(rt2[x],0,n,getdis(_fa[x],st),k);
//		x=_fa[x];
//	}
//}
//int qry(int x,int k) {
//	int pre=0,st=x,ans=0;
//	while(x) {
//		if(k<getdis(x,st)) {pre=x;
//			x=_fa[x];	continue;
//		}
//		ans+=t1.query(rt1[x],0,n,0,k-getdis(x,st));
//		if(pre) ans-=t2.query(rt2[x],0,n,0,k-getdis(pre,st));
//		pre=x;
//		x=_fa[x];
//	}
//	return ans;
//}
//
inline void upd(int x,int k) {
	int _x=x;
	while(x) { /*rt1 or 2*/
		t1.update(rt1[x],0,n,getdis(x,_x),k);
		if(_fa[x]) t2.update(rt2[x],0,n,getdis(_fa[x],_x),k);
		x=_fa[x];
	}
}
inline int qry(int x,int k) {
	int _x=x,ans=0,pre=0;
	while(x) {
		if(getdis(x,_x)>k) {
			pre=x;
			x=_fa[x];
			continue;
		}
		ans+=t1.query(rt1[x],0,n,0,k-getdis(x,_x));
		if(pre) ans-=t2.query(rt2[pre],0,n,0,k-getdis(x,_x));
		pre=x;
		x=_fa[x];
	}
	return ans;
}
const int inf=1e9+7;
int val[N];
void init() {
	n=read(),m=read();
	for(int i=1; i<=n; i++) val[i]=read();
	for(int i=1; i<n; i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs1(1,0);
	dfs2(1,1);
	ms[0]=inf;
	getsiz(1,0,n);
	treediv(_rt,n); //
	for(int i=1; i<=n; i++) {
		upd(i,val[i]);
	}
}
int main() {
//	fil();
	init();
//	for(int i=1; i<=n; i++) cout<<_fa[i]<<" "; return 0;
	int las=0;
	for(int i=1; i<=m; i++) {
		int op=read(),u=read(),v=read();
		u^=las,v^=las;
		if(op==1) upd(u,v-val[u]),val[u]=v;
		if(op==0) {
			las=qry(u,v),printf("%d\n",las); //return 0;
		}
	}
	return 0;
}

