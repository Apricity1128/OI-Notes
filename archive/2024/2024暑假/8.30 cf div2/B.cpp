#include <bits/stdc++.h>
#define int long long
#define ll long long
using namespace std;
const int N=1e5+100;
vector<ll>s[N*2];
int n,m,r,mm;
ll wl[N],w[N];
	ll tree[N*4],tag[N*4];
	void push_up(int p){
		tree[p]=(tree[p*2]%m+tree[p*2+1]%m)%m;
		return ;
	}
	void build(int p,int l,int r){
		if(l==r) {
			tree[p]=wl[l]%m;
			return ;
		}
		int mid=l+r>>1;
		build(p<<1,l,mid);
		build(p<<1|1,mid+1,r);
		push_up(p);
	}
	void push_down(int p,int l,int r){
		int mid=l+r>>1;
		tree[p*2]=(tree[p*2]%m+tag[p]%m*(mid-l+1)%m)%m;
		tree[p*2+1]=(tree[p*2+1]%m+tag[p]%m*(r-mid)%m)%m;
		tag[p*2]=(tag[p*2]%m+tag[p]%m)%m;
		tag[p*2+1]=(tag[p*2+1]%m+tag[p]%m)%m;
		tag[p]=0;
		return ; 
	}
	void update(int p,int l,int r,int nl,int nr,ll k){
		if(nl<=l&&r<=nr) {
			tree[p]=(tree[p]%m+k*(r-l+1)%m)%m;
			tag[p]=(tag[p]%m+k%m)%m;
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
			return tree[p]%m;
		}
		int mid=l+r>>1;
		ll ans=0;
		push_down(p,l,r);
		if(nl<=mid) ans=(ans%m+query(p*2,l,mid,nl,nr)%m)%m;
		if(mid<nr) ans=(ans%m+query(p*2+1,mid+1,r,nl,nr)%m)%m;
		return ans;
	}
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int fa[N],dep[N],siz[N],id[N],top[N],son[N];
int cnt;

	void dfs1(int x,int f){
		siz[x]=1;
		dep[x]=dep[f]+1;
		fa[x]=f;
		int maxson=-1;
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
	
	void cao1(int x,int y,int z){
		while(top[x]!=top[y]){
			if(dep[top[x]]<dep[top[y]]) swap(x,y);
			update(1,1,n,id[top[x]],id[x],z);
			x=fa[top[x]];
		}
		if(dep[x]>dep[y]) swap(x,y);
		if(x==y) return ;
		update(1,1,n,id[x]+1,id[y],z);
		return ;
	}
	int cao2(int x,int y){
		int ans=0;
		while(top[x]!=top[y]){
			if(dep[top[x]]<dep[top[y]]) swap(x,y);
			ans+=query(1,1,n,id[top[x]],id[x]);
			x=fa[top[x]];
		}
		if(dep[x]>dep[y]) swap(x,y);
		ans=(ans%m+query(1,1,n,id[x],id[y])%m)%m;
		return ans%m;
	}
	void cao3(int x,int z){
		update(1,1,n,id[x],id[x]+siz[x]-1,z);
		return ;
	}
	int cao4(int x){
		return query(1,1,n,id[x],id[x]+siz[x]-1);
	}
void work() {
	int n=read(),w=read();
	mm=1e18;
	for(int i=2;i<=n;i++) {
		s[p[i]].push_back(i);
	}
	dfs1(1,0);
	dfs2(1,1);
	build(1,1,n);
	for(int i=1;i<=n;i++) {
		cao1(i,i%n+1,1);
	}
	for(int i=1;i<n;i++) {
		int x=read(),y=read();
		
	}
}
signed main(){
	cin>>n>>mm>>r>>m;
	for(int i=1;i<=n;i++) cin>>w[i];
	int x,y;
	for(int i=1;i<n;i++) {
		cin>>x>>y;
		s[x].push_back(y);
		s[y].push_back(x); 
	}
	dfs1(r,0);
	dfs2(r,r);
	build(1,1,n);
	for(int i=1;i<=mm;i++){
		int op;
		cin>>op;
		if(op==1){
			int x,y,z;
			cin>>x>>y>>z;
			cao1(x,y,z);
		}	
		if(op==2){
			int x,y;
			cin>>x>>y;
			cout<<cao2(x,y)%m<<endl;
		}
		if(op==3){
			int x,z;
			cin>>x>>z;
			cao3(x,z);
		}
		if(op==4){
			int x;
			cin>>x;
			cout<<cao4(x)%m<<endl;
		}
	}
	return 0;
}
