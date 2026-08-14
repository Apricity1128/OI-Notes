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
	freopen("P3979_5.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=2e5+5;
int w[N],dep[N],top[N],son[N],f[N],siz[N],wl[N],id[N],tot;
vector<int>s[N];
void dfs1(int x,int fa) {
	siz[x]=1;dep[x]=dep[fa]+1;f[x]=fa;int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
		siz[x]+=siz[y];
	}
}
void dfs2(int x,int topf) {
	top[x]=topf;id[x]=++tot;wl[tot]=w[x];
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int y:s[x]) {	
		if(y==f[x]||y==son[x]) continue ;
		dfs2(y,y);
	}
}
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid ((l+r)>>1)
int t[N*4],tag[N*4];
inline void push_up(int p) {
	t[p]=min(t[ls(p)],t[rs(p)]);
}
inline void push_down(int p) {
	if(tag[p]==-1) return ;
	tag[ls(p)]=tag[p],tag[rs(p)]=tag[p];
	t[ls(p)]=tag[p],t[rs(p)]=tag[p];
	tag[p]=-1;
	return ; 
}
void build(int p,int l,int r) {
	tag[p]=-1;
	t[p]=2147483647;
	if(l==r) {
		t[p]=wl[l];return ;
	}
	build(ls(p),l,mid);build(rs(p),mid+1,r);
	push_up(p);
}
void update(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		t[p]=k;tag[p]=k;return ;
	}
	push_down(p);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
	return ;
}
int query(int p,int l,int r,int nl,int nr) {
	if(nr<nl) return 2147483647;
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	push_down(p);
	int ans=2147483647;
	if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr));
	if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr));
	return ans;
}
int n;
void upd(int x,int y,int w) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		update(1,1,n,id[top[x]],id[x],w);
		x=f[top[x]];		
	}
	if(dep[x]>dep[y]) swap(x,y);
	update(1,1,n,id[x],id[y],w);
	return ;
}
int find(int x,int y) {
	int p=*prev(upper_bound(s[x].begin(),s[x].end(),id[y],[](int val,int x){
		return id[x]>=val;
	}));
	return p;
}
int ask(int x,int rt) {
	if(x==rt) return query(1,1,n,1,n);
	if(id[x]<=id[rt]&&id[rt]<=id[x]+siz[x]-1) {
		int kson=find(x,rt);
//		cout<<kson<<endl;
		return min(query(1,1,n,1,id[kson]-1),query(1,1,n,id[kson]+siz[kson],n));
	}
//	cout<<"case3\n";
	return query(1,1,n,id[x],id[x]+siz[x]-1);
}
int main(){
//	fil();
	n=read();
	int m=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		w[i]=read();
	}
	dfs1(1,0);dfs2(1,1);build(1,1,n);
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end(),[](int a,int b){
			return id[a]<id[b];
		});
	}
	int id=read();
	for(int i=1;i<=m;i++) {
		int op=read();
//		cout<<op<<" ";
		if(op==1) {
			id=read();
		}
		if(op==2) {
			int x=read(),y=read(),z=read();
			upd(x,y,z);
//			cout<<x<<" "<<y<<" "<<z<<endl;
		}
		if(op==3) {
			int x=read();
			printf("%d\n",ask(x,id));
		}
	}return 0;
	return 0;
}

