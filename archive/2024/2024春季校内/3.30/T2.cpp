#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define pii pair<int,int>
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=4e5+5;
int id[N];
int cnt,W[N];
pii w[N];
vector<int>s[N];
void dfs(int x,int fa) {
	for(int y:s[x]) {
		if(y==fa) continue;		W[y]+=W[x];
		dfs(y,x);
	}
	id[x]=++cnt;
}
int tot;
struct line{
	int k,b;
}l[N*10];
int calc(int id,int x) {
	return l[id].k*x+l[id].b;
}
struct tree{
	int ls,rs,v;
}t[N*30];
const int inf=1e18;
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
#define mid (l+r>>1)
void upd(int &p,int l,int r,int id) {
	if(!p) {
		return p=++cnt,t[p].v=id,void(); // Memory: O(n) 
	}
	if(calc(t[p].v,mid)>calc(id,mid)) swap(t[p].v,id);
	if(calc(t[p].v,l)>calc(id,l)) upd(ls(p),l,mid,id);
	if(calc(t[p].v,r)>calc(id,r)) upd(rs(p),mid+1,r,id);
	
}
int qry(int &p,int l,int r,int x) {
	if(!t[p].v) return inf; /*?*/
	if(l==r) return calc(t[p].v,x);
	int ans=calc(t[p].v,x);
	if(x<=mid) ans=min(ans,qry(ls(p),l,mid,x));
	else ans=min(ans,qry(rs(p),mid+1,r,x));
	return ans;
} 
#undef ls
#undef rs
int rt[N*32];
int n;
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
void update(int p,int l,int r,int x,int id) {
	upd(rt[p],1,n,id);
	if(l==r) {
		 return ;
	}
	if(x<=mid) update(ls(p),l,mid,x,id);
	else update(rs(p),mid+1,r,x,id);
}
int query(int p,int l,int r,int nl,int nr,int x) {
	if(nl>nr) return 0;
	if(nl<=l&&r<=nr) {
		return qry(rt[p],1,n,x);	
	}
	int ans=inf;
	if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr,x));
	if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr,x));
	return ans;
}
int b[N];
int L[N];
#define fi first
#define se second
int dp[N],p[N],q[N];
int m=0;
void work(int x,int fa) {
	b[++m]=W[x];
	int v=w[lower_bound(b+1,b+1+m,W[x]-L[x])-b].fi;
	dp[x]=query(1,1,n,id[x]+1,id[v],p[x])+W[x]*p[x]+q[x];
	l[++tot]=line{-1*W[x],dp[x]};
	update(1,1,n,id[x],tot);
	for(int y:s[x]) {
		if(y==fa) continue;
		work(y,x);
	}
	m--;
}
bool cmp(pii a,pii b) {
	return a.se<b.se;
}
int fa[N];
signed main(){
	//fil();
	n=read();
	int tt=read();
	for(int i=2;i<=n;i++) {
		fa[i]=read(),W[i]=read(),p[i]=read(),q[i]=read(),L[i]=read();
		s[fa[i]].push_back(i);
	}
	dfs(1,0);
	for(int i=1;i<=n;i++) w[i]=pii(i,W[i]);
	sort(w+1,w+1+n,cmp);
//	for(int i=1;i<=n;i++) b[i]=w[i].se;
	work(1,0);
	for(int i=2;i<=n;i++) printf("%lld\n",dp[i]);
	return 0;
}

