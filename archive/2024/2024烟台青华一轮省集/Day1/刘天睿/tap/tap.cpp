#include <bits/stdc++.h>
#define int long long
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
//const int N=1e5+500;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("P2597_4.in","r",stdin); 
	freopen("tap.out","w",stdout);
}
const int N=1e6+5;int res[N];
struct seg{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1) 
	int t[N*4];
	seg() { memset(t,-1,sizeof t); }
	void push_down(int p) {
		if(t[p]!=-1) t[ls(p)]=t[rs(p)]=t[p],t[p]=-1;
	}
	void update(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			return t[p]=k,void();
		}
		push_down(p); 
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	}
	int query(int p,int l,int r,int x) {
		if(l==r) return t[p];
		push_down(p);
		if(x<=mid) return query(ls(p),l,mid,x);
		else return query(rs(p),mid+1,r,x); 
	}
}t;
int n;
struct Bit{
	#define lowbit(x) (x&-x)
	int t[N];
	void upd(int x,int k) {
		while(x<=2*n) t[x]+=k,x+=lowbit(x); 
	} 
	int qry(int x) {
		int res=0;
		while(x) res+=t[x],x-=lowbit(x);
		return res;
	}
}bit;
const ll mod=1e9+7;

struct tree{
	int fa[N][21],dep[N],siz[N];
	vector<int>s[N];
	void insert(int x,int _fa) {
		dep[x]=dep[_fa]+1;fa[x][0]=_fa;
		for(int i=1;i<20;i++) fa[x][i]=fa[fa[x][i-1]][i-1];
		s[_fa].push_back(x);s[x].push_back(_fa);
	}
	int lca(int x,int y) {
		if(dep[x]<dep[y]) swap(x,y); 
		int k=dep[x]-dep[y];
		for(int i=19;i>=0;i--) if(k>=(1<<i)) x=fa[x][i],k-=(1<<i);
		if(x==y) return x;
		for(int i=19;i>=0;i--) if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
		return fa[x][0];
	}
	int v[N],sum[N][20];
	void upd(int x,int val) {
		v[x]+=val;
	} 
	void init() {
		for(int i=1;i<=n;i++) {
			sum[i][0]=v[i];
			for(int j=1;j<20;j++) {
				sum[i][j]=sum[i][j-1]+sum[fa[i][j-1]][j-1];
			}
		}
	}
	void dfs(int x,int fa) {
		siz[x]=1;
		res[x]=res[fa]+1;
		for(int y:s[x]) {
			if(y==fa) continue;
			dfs(y,x); 
			siz[x]+=siz[y];
		}
	}
	int query(int x,int y) { //x is anc of y 
		int ans=0;
		for(int i=19;i>=0;i--) if(dep[fa[y][i]]>=dep[x]) ans+=sum[y][i],y=fa[y][i],ans%=mod;
		return ans; 
	}
}t1,t2,t3;
vector<int>s[N],g[N];
ll ksm(ll a,ll b) {
	if(b==1) return a;
	ll s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int ru[N];
struct node{
	int l,r,h;
}a[N];
vector<int>gL[N],gR[N];
int dom[N],vL[N],vR[N];
signed main() {
//	fil();
	n=read();
	for(int i=n;i>=1;i--) {
		a[i].l=read(),a[i].r=read(),a[i].h=i;
	}
	t.update(1,1,2*n,1,2*n,0);
	for(int i=1;i<=n;i++) {
		int L=t.query(1,1,2*n,a[i].l),R=t.query(1,1,2*n,a[i].r);
		t1.insert(i,L),t2.insert(i,R); 
		gL[L].push_back(i);gR[R].push_back(i);
		dom[i]=t3.lca(L,R);t3.insert(i,dom[i]);
		bit.upd(a[i].r,1);
		vL[i]=bit.qry(a[i].l-1),vR[i]=bit.qry(a[i].r);
		t.update(1,1,2*n,a[i].l,a[i].r,i);
	}
	memset(bit.t,0,sizeof bit.t);
	for(int i=1;i<=n;i++) {
		bit.upd(a[i].r,1);
		for(int y:gL[i]) {
			vL[y]-=bit.qry(a[y].l-1);
		}
		for(int y:gR[i]) {
			vR[y]-=bit.qry(a[y].r);
		}
	} 
	for(int i=1;i<=n;i++) {
		t1.upd(i,vL[i]);
		t2.upd(i,vR[i]);
	}
	ll res=0;
	t1.init(),t2.init();
	for(int i=1;i<=n;i++) {
		int cnt=t2.query(dom[i],i)-t1.query(dom[i],i);
		res=(res+ksm(cnt,mod-2)%mod)%mod;
	}
	cout<<res;
	return 0;
}
