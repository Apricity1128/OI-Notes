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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int siz[N],dep[N],id[N],w[N],wl[N],son[N],top[N]; 
void dfs1(int x,int fa) {
	f[x]=fa;
	siz[x]=1;
	dep[x]=dep[fa]+1;
	int maxson=-1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,W=s[x][i].w;
		if(y==fa) continue;	
		w[y]=W;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];
			son[x]=y;
		}
	}
}
int cnt;

void dfs2(int x,int topf) {
	top[x]=topf;
	id[x]=++cnt;
	wl[cnt]=w[x];
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==son[x]||y==f[x]) continue;
		dfs2(y,y);
	}
}
int t[N*4],tag[N*4];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid (l+r>>1)
void push_up(int p) {
	t[p]=t[ls(p)]+t[rs(p)];
}
void build(int p,int l,int r) {
	if(l==r) {
		t[p]=w[l];
		return ;
	}
	build(ls(p),l,mid);build(rs(p),mid+1,r);
	push_up(p);
}
void update(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		t[p]+=k*(r-l+1);
		tag[p]+=k;
		return ;
	}
	push_down(p,l,r);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	push_up(p); 
}
int query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	push_down(p,l,r);
	int ans=0;
	if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
	if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
	return ans;
}
void tadd(int x,int y,int k) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		update(1,1,n,id[top[x]],id[x],k);
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	if(x==y) return ;
	update(1,1,n,id[x]+1,id[y],k);
}
int task(int x,int y) {
	int ans=0;
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		ans+=query(1,1,n,id[top[x]],id[x]);
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	if(x==y) return ;
	ans+=query(1,1,n,id[x]+1,id[y],k);
	return ans; 
}
bool check(int mid) {
	build()
	for(int i=1;i<=m;i++) {
		
	}			
}
int main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});s[v].push_back(node{u,w});
	}	
	dfs1(1,0);dfs2(1,1);
	build(1,1,n);
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		route[i]=line{u,v,task(u,v)};
		
	}
	int L=0,R=1e15,mid,res;
	while(L<=R) {
		mid=L+R>>1;
		if(check(mid)) {
			
		}else{
			
		}
	}
	return 0;
}

