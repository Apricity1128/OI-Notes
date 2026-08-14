#include <bits/stdc++.h>
#define ll long long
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
	freopen("P1600_8.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=9e5+50;
int siz[N],dep[N],son[N],f[N],top[N];
struct seg{
	struct tree{
		int ls,rs,v;
	}t[N*60];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid ((l+r)>>1)
	void push_up(int p) {
		t[p].v=t[ls(p)].v+t[rs(p)].v;
	}
	int cnt;
	void update(int &p,int l,int r,int x,int k) {
		if(!p) p=++cnt;	
		t[p].v+=k;
		if(l==r) {
			return ;
		}
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
//		push_up(p);
	}
	int merge(int p,int q,int l,int r) {
		if(!p||!q) return p+q;
		if(l==r) return t[p].v+=t[q].v,p;
		ls(p)=merge(ls(p),ls(q),l,mid);
		rs(p)=merge(rs(p),rs(q),mid+1,r);
		return push_up(p),p;
	}
	int query(int p,int l,int r,int x) {
		if(l==r) return t[p].v;
		if(x<=mid) return query(ls(p),l,mid,x);
		else return query(rs(p),mid+1,r,x);
	}
}t1,t2;
vector<int>s[N];
int ans[N];
void dfs1(int x,int fa) {
	f[x]=fa;
	dep[x]=dep[fa]+1;
	siz[x]=1;
	int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>=maxson) {
			maxson=siz[y];son[x]=y;
		}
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
int n;
int r1[N],r2[N],t[N];
vector<int>v1[N],v2[N];
int lca(int x,int y) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
void dfs(int x,int fa) {
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		r1[x]=t1.merge(r1[x],r1[y],1,3*n);
		r2[x]=t2.merge(r2[x],r2[y],1,3*n);
	}
} 
int m;
int main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs1(1,0);dfs2(1,1);
	for(int i=1;i<=n;i++) t[i]=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		t1.update(r1[u],1,3*n,dep[u],1);
		int _lca=lca(u,v),dis=dep[u]+dep[v]-2*dep[_lca];
		if(dep[u]-dep[_lca]==t[_lca]) ans[_lca]--;
		t2.update(r2[v],1,3*n,dis-dep[v]+n,1);
		v1[_lca].push_back(dep[u]);v2[_lca].push_back(dis-dep[v]+n);
	}
	dfs(1,0);
	for(int i=1;i<=n;i++) {
		printf("%d ",ans[i]);
	}
	return 0;
}

