#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=2e5+100;
int w[N];
vector<int>s[N];
struct SEG{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define MID int mid=l+r>>1;
	int tree[N*4],tag[N*4];
	void push_up(int p){
		tree[p]=max(tree[ls(p)],tree[rs(p)]);
	}
	void push_down(int p,int l,int r){
		MID;
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
		tree[ls(p)]+=tag[p]*(mid-l+1),tree[rs(p)]+=tag[p]*(r-mid);
		tag[p]=0;
		return ; 
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k*(r-l+1);
			tag[p]+=k;
			return ;
		}
		MID;
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ; 
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		MID;
		int ans=0;
		push_down(p,l,r);
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
}t;
int fa[N];int dfx,dfn[N],siz[N],inv[N];

void dfs1(int x,int f){
	fa[x]=f;
	siz[x]=1;
	dfn[x]=++dfx;
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
	}
}
bool vis[N];
int main(){
	int n=read(),m=read();
	for(int i=1;i<=n;i++) w[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs1(1,0);
	for(int i=1;i<=m;i++) {
		string s;
		cin>>s;
		int x=read();
		if(s[0]=='Q') {
			while(!vis[n])
		}else{
			while(!vis[x]&&x) {
				vis[x]=1;
				t.update(1,1,n,dfn[x],dfn[x]+siz[x]-1,w[x]);
				x=fa[x];
			}
			
		}
	}
	return 0;
}

