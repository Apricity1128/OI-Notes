#include <bits/stdc++.h>
#define ll long long
#define int ll
using namespace std;
int n,m;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("fake.in","r",stdin);
	freopen("fake.out","w",stdout);
}
const int N=4e5+100;
ll wl[N],w[N],c[N];
ll tree[N*4],tag[N*4];
void push_up(int p){
	tree[p]=min(tree[p*2],tree[p*2+1]);
	return ;
}
void build(int p,int l,int r){
	if(l==r) {
		tree[p]=wl[l];
		return ;
	}
	int mid=l+r>>1;
	build(p<<1,l,mid);
	build(p<<1|1,mid+1,r);
	push_up(p);
}
void push_down(int p,int l,int r){
	int mid=l+r>>1;
	tree[p*2]+=tag[p];
	tree[p*2+1]+=tag[p];
	tag[p*2]=(tag[p*2]+tag[p]);
	tag[p*2+1]=(tag[p*2+1]+tag[p]);
	tag[p]=0;
	return ; 
}
void update(int p,int l,int r,int nl,int nr,ll k){
	if(nl<=l&&r<=nr) {
		tree[p]=(tree[p]+k);
		tag[p]=(tag[p]+k);
		return ;
	}
	int mid=l+r>>1;
	push_down(p,l,r);
	if(nl<=mid) update(p*2,l,mid,nl,nr,k);
	if(mid<nr) update(p*2+1,mid+1,r,nl,nr,k);
	push_up(p);
	return ; 
}
ll query(int p,int l,int r,int nl,int nr){
	if(nl<=l&&r<=nr){
		return tree[p];
	}
	int mid=l+r>>1;
	ll ans=0x3f3f3f3f;
	push_down(p,l,r);
	if(nl<=mid) ans=min(ans,query(p*2,l,mid,nl,nr));
	if(mid<nr) ans=min(ans,query(p*2+1,mid+1,r,nl,nr));
	return ans;
}
vector<int>s[N],fake[N];
int fa[N],dep[N],siz[N],id[N],top[N],son[N];
int cnt;
void dfs1(int x,int f){
	siz[x]=1;
	dep[x]=dep[f]+1;
	fa[x]=f;
	int maxson=-1;	
//	cout<<x<<"!\n ";
//cout<<s[x].size()<<"siz)";
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(y==f) continue;		
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson){
			maxson=siz[y];
			son[x]=y;
		}
	}
	return ;
}
void dfs2(int x,int topf){
	id[x]=++cnt;
	wl[cnt]=w[x];
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(y==fa[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
bool cmp(int a,int b){
	return id[a]<id[b];
}
void cao1(int x,int y,int z){
	while(top[x]!=top[y]){
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		update(1,1,n,id[top[x]],id[x],z);
		x=fa[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	update(1,1,n,id[x],id[y],z);
	return ;
}
int cao2(int x,int y){
	int ans=0x3f3f3f3f;
	while(top[x]!=top[y]){
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		ans=min(ans,query(1,1,n,id[top[x]],id[x]));
		x=fa[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	ans=min(ans,query(1,1,n,id[x],id[y]));
	return ans;
}
int res=0;
void dfs3(int x,int fa){
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs3(y,x);
	}
	for(int i=0;i<fake[x].size();i++) {
		int y=fake[x][i];
		if(cao2(x,y)>0) {	
			cao1(x,y,-1);
			res++;
		}
	}
}
signed main(){
	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		w[i]=read();
	}
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs1(1,0);
	dfs2(1,1);
	build(1,1,n);	
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		if(id[u]>id[v]) swap(u,v);
		fake[u].push_back(v);
	}
	for(int i=1;i<=n;i++) sort(fake[i].begin(),fake[i].end(),cmp);
	dfs3(1,0);
	cout<<res<<endl;
	return 0;
}
