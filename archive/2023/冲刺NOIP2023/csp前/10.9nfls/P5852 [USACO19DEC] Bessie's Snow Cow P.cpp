#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,q;
const int N=5e5+100;
struct SEG{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define MID int mid=l+r>>1;
	int tree[N*4],tag[N*4];
	void push_up(int p){
		tree[p]=tree[ls(p)]+tree[rs(p)];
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
vector<int>s[N];
int dfx,dfn[N],siz[N],inv[N];
void dfs1(int x,int fa){
	dfn[x]=++dfx;
	inv[dfx]=x;
	siz[x]=1;
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
	}
}
set<int>st[N];
signed main(){
	n=read(),q=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs1(1,0);
	while(q--){
		int op=read(),x=read();
		if(op==1){
			int c=read();
			int l=dfn[x],r=dfn[x]+siz[x]-1;
			auto pos=st[c].upper_bound(l);
			if(pos!=st[c].begin()) {
				pos--;
				if(dfn[x]>=*pos&&*pos+siz[inv[*pos]]>=dfn[x]+siz[x]) continue;
			}
			pos=st[c].lower_bound(l);
			while(pos!=st[c].end()&&*pos<=r) {
				t.update(1,1,n,*pos,*pos+siz[inv[*pos]]-1,-1);
				st[c].erase(pos);
				pos=st[c].lower_bound(*pos);
			}
			t.update(1,1,n,l,r,1);
			st[c].insert(dfn[x]);
		}else{
			printf("%lld\n",t.query(1,1,n,dfn[x],dfn[x]+siz[x]-1));
		}
	} 
	return 0;
}

