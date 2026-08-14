#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("ex_capital3.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e5+50;
int f[N][20],dep[N],id[N],dfn[N],siz[N],cnt;
vector<int>s[N];
void dfs1(int x,int fa) {
	f[x][0]=fa;
	dep[x]=dep[fa]+1;
	id[x]=++cnt;dfn[cnt]=x;
	siz[x]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
	}
}
int lca(int x,int y) {
	if(dep[x]<dep[y]) swap(x,y);
	int k=dep[x]-dep[y];
	for(int i=19;~i;i--) if(k>=(1<<i)) k-=(1<<i),x=f[x][i];
	if(x==y) return x;
	for(int i=19;i>=0;i--) {
		if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	}
	return f[x][0];
}
struct sgt{
	int t[N*4],tag[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid ((l+r)>>1)
	inline void push_up(int p) {
		t[p]=max(t[ls(p)],t[rs(p)]);
	}
	inline void push_down(int p) {
		if(!tag[p]) return ;
		t[ls(p)]+=tag[p],t[rs(p)]+=tag[p];
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
		tag[p]=0;return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			t[p]+=k,tag[p]+=k;
			return ; 
		}
		push_down(p);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);return ;
	}
	int query(int p,int l,int r) {
		if(l==r) {
			return l;
		}
		push_down(p);
		if(t[ls(p)]>=t[rs(p)]) return query(ls(p),l,mid);
		else return query(rs(p),mid+1,r);
	}
	int qry(int p,int l,int r,int x) {
		if(l==r) {
			return t[p];
		}
		push_down(p);
		if(x<=mid) return qry(ls(p),l,mid,x);
		else return qry(rs(p),mid+1,r,x); 
	}
	#undef mid
}t/*Tree*/,tid/*id*/;
int n;
int kanc(int rt,int x,int k) {
	int _lca=lca(x,rt);
	int d=dep[x]-dep[_lca];
	if(k<=d) {
		for(int i=19;i>=0;i--) if(k>=(1<<i)) k-=(1<<i),x=f[x][i];
		return x;
	}
	k=(k-d);
	k=(dep[rt]-dep[_lca]-k);
	if(k<=0) return rt;
	for(int i=19;i>=0;i--) if(k>=(1<<i)) k-=(1<<i),rt=f[rt][i];
	return rt;
}
int dis(int x,int y) {
	return dep[x]+dep[y]-dep[lca(x,y)]*2;
}
int findson(int rt,int u,int v) {
	return kanc(1,v,dis(u,v)-1);
	/*return *--upper_bound(s[u].begin(),s[u].end(),id[v],[](int a,int b) {
		return id[a]<id[b];
	});*/
}
void treeadd(int rt,int x,int k) {
	if(x==rt) {
		t.update(1,1,n,1,n,k);return ;
	}
	if(id[x]<id[rt]&&id[rt]<=id[x]+siz[x]-1) {
		int v=findson(1,x,rt);
		t.update(1,1,n,1,id[v]-1,k);
		t.update(1,1,n,id[v]+siz[v],n,k);
		return ;
	}
	t.update(1,1,n,id[x],id[x]+siz[x]-1,k);
	return ;
}

vector<int>upd;
const int inf=1e7;
int k;
bool check(int rt,int mid) {
	int tot=0;
	while(1) {
		int maxdep=dfn[t.query(1,1,n)];
		if(t.qry(1,1,n,id[maxdep])-1<=mid) {
			return 1;
		}
		int _kanc=kanc(rt,maxdep,mid-1);
		upd.push_back(_kanc);
		treeadd(rt,_kanc,-inf);
		if(kanc(rt,maxdep,0)!=rt&&kanc(rt,maxdep,1)!=rt)tot++;
		if(tot>k) return false;
	}
}
int work(int rt,int l,int r) {
	if(l<=0) l=1;
	if(r>=n) r=n;
	int res=-1;
	while(l<=r) {
		int mid=(l+r)/2;
		if(check(rt,mid)) {
			res=mid;r=mid-1;
		}else{
			l=mid+1;
		}
		for(int x:upd) treeadd(rt,x,inf);
		upd.clear();
	}
	return res;
}
int ans[N];
void dfs(int x,int fa) {
//	cout<<"rt:"<<x<<endl;
//	for(int i=1;i<=n;i++) {
//		cout<<t.qry(1,1,n,id[i])<<" "; 
//	}
//	cout<<endl;
//	cout<<x<<" "<<ans[x]<<endl; 
	for(int y:s[x]) {
		if(y==fa) continue;
		t.update(1,1,n,1,n,1);
		t.update(1,1,n,id[y],id[y]+siz[y]-1,-2);
		ans[y]=work(y,ans[x]-2,ans[x]+2);
		dfs(y,x);
		t.update(1,1,n,id[y],id[y]+siz[y]-1,2);
		t.update(1,1,n,1,n,-1);
	}
}
void work() {
	n=read();
	k=read();
	cnt=0;
	for(int i=1;i<=2*n;i++) {
		s[i].clear(),id[i]=dfn[i]=siz[i]=0;
		for(int j=0;j<20;j++) f[i][j]=0;
		
	} 
	for(int i=1;i<=4*n;i++) t.t[i]=t.tag[i]=0;
	for(int i=1;i<n;i++) {
		int u=read(),v=i+1;
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs1(1,0);
	
//	for(int i=1;i<=n;i++) sort(s[i].begin(),s[i].end(),[](int a,int b){
//		return id[a]<id[b];
//	});
	for(int i=1;i<20;i++) {
		for(int j=1;j<=n;j++) {
			f[j][i]=f[f[j][i-1]][i-1];
		}
	}
	for(int i=1;i<=n;i++) t.update(1,1,n,id[i],id[i],dep[i]);
	ans[1]=work(1,1,n); 
	cout<<ans[1]<<endl;
}
signed main(){
//	fil();
		int T=read();while(T--) work();
//	dfs(1,0);
	 
//	for(int i=1;i<=n;i++) cout<<(ans[i]<0?99:ans[i])<<" ";
	return 0;
}

