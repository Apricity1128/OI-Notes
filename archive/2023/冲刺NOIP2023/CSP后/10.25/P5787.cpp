#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("P5787 .in","r",stdin);
	freopen("P5787 .out","w",stdout);
}
struct line{
	int x,y;
};
struct node{
	int p,x,fx,y,sx;
};
const int N=2e5+100;
int n;
stack<node>s;
struct dsu{
	int f[N],siz[N];
	void init() {
		for(int i=1;i<=2*n;i++) f[i]=i,siz[i]=1;
	}
	int find(int x) {
		if(f[x]==x) return x;
		else return find(f[x]);
	}
	void merge(int p,int x,int y){
		int u=find(x),v=find(y);
		if(u==v) {
			return ;
		}
		if(siz[u]>siz[v]) swap(u,v);
		s.push(node{p,u,f[u],v,siz[u]});
		f[u]=v;
		siz[v]+=siz[u];
	}
	void del(int p) {
		while(!s.empty()&&s.top().p==p){
			node x=s.top();s.pop();
			f[x.x]=x.fx;
			siz[x.y]-=x.sx;
		}
	}
	bool pan(int x,int y) {
		int u=find(x),v=find(y);
		if(u==v) return 0;
		else return 1;
	}
}d;
struct SEG{
	vector <line> tree[N*4];
	#define MID int mid=l+r>>1;
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void update(int p,int l,int r,int nl,int nr,line k){
		if(nl<=l&&r<=nr) {
			tree[p].push_back(k);
			return ;
		}
		MID;
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		return ;
	}
	void dfs(int p,int l,int r) {
		int ans=1;
		for(int i=0;i<tree[p].size();i++) {
			int u=tree[p][i].x,v=tree[p][i].y;
			if(!d.pan(u,v)) {
				ans=0;
				for(int j=l;j<=r;j++) {
					puts("No");
				}
				break;				
			}
			d.merge(p,tree[p][i].x,tree[p][i].y+n);
			d.merge(p,tree[p][i].x+n,tree[p][i].y);
		}
		MID;
		if(ans==1) {
			if(l==r) puts("Yes");
			else dfs(ls(p),l,mid),dfs(rs(p),mid+1,r);
		}
		d.del(p);
		return ;
	}
}t;
int m,k;
int main(){
	n=read(),m=read(),k=read();
	for(int i=1;i<=m;i++) {
		int x=read(),y=read(),l=read()+1,r=read();
		t.update(1,1,k,l,r,line{x,y});
	}
	d.init();
	t.dfs(1,1,k);
	return 0;
}

