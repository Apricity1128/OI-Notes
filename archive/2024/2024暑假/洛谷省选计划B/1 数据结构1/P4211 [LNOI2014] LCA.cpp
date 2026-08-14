#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
const int SIZE=1<<14;
char getc(){
    static char buf[SIZE],*begin=buf,*end=buf;
    if(begin==end){
        begin=buf;
        end=buf+fread(buf,1,SIZE,stdin);   //精髓读入
    }
    return *begin++;   //返回读入 
}
//#define getchar getc
using namespace std;
inline int read(){
//	int x=0;cin>>x;
//	return x;
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("transport20.in","r",stdin);
//	freopen("data.out","w",stdout);
}
int n,m;
struct node{
	int z,id,typ;
};
const int N=3e5+100;
vector<node>Q[N];
vector<int>s[N];
int siz[N],dep[N],f[N],top[N],d[N],son[N],_w[N];
void dfs1(int x,int fa) {
	int maxson=-1;
	siz[x]=1;dep[x]=dep[fa]+1;f[x]=fa;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
	}
}
int cnt,id[N];
void dfs2(int x,int topf) {
	id[x]=++cnt;
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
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
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid ((l+r)>>1)
int t[N*4],tag[N*4],a[N],b[N];
void push_up(int p) {
	t[p]=t[ls(p)]+t[rs(p)];
}
void push_down(int p,int l,int r) {
	if(tag[p]==0) return ;
	tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
	t[ls(p)]+=tag[p]*(mid-l+1),t[rs(p)]+=tag[p]*(r-mid);
	tag[p]=0;
}
void update(int p,int l,int r,int nl,int nr,int k) {
	if(nl>nr) return ;
	if(nl<=l&&r<=nr) {
		t[p]+=k*(r-l+1);
		tag[p]+=k;return ;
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
void upd(int x,int y) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		update(1,1,n,id[top[x]],id[x],1);
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	update(1,1,n,id[x],id[y],1);
	return ;
} 
int qry(int x,int y) {
	int ans=0;
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		ans+=query(1,1,n,id[top[x]],id[x]);
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	ans+=query(1,1,n,id[x],id[y]);
	return ans;
}
//int _lca;
//inline int dis(int x,int y) {
//	_lca=lca(x,y);
//	return d[x]+d[y]-2*d[_lca];
//}
int ans[N];
signed main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<n;i++) {
		int f=read()+1;
		s[f].push_back(i+1);s[i+1].push_back(f);
	} 
	dfs1(1,0);dfs2(1,1);
	for(int i=1;i<=m;i++) {
		int l=read()+1,r=read()+1,z=read()+1;
		Q[l-1].push_back(node{z,i,-1});
		Q[r].push_back(node{z,i,1});
	}
	for(int i=1;i<=n;i++) {
		upd(1,i);
//		cout<<i<<" "<<t[1]<<endl;
		for(int j=0;j<Q[i].size();j++) {
//			cout<<Q[i][j].id<<" "<<Q[i][j].typ<<" "<<qry(1,1)<<endl;
			ans[Q[i][j].id]+=(Q[i][j].typ*qry(1,Q[i][j].z));
		}
	}
	for(int i=1;i<=m;i++) printf("%lld\n",ans[i]%(201314));
	return 0;
}

