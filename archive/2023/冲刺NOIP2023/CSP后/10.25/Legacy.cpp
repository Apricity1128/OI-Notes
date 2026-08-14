#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("Legacy.in","r",stdin);
	freopen("Legacy.out","w",stdout);
}
const int N=8e5;
struct node{
	int v,w;
	bool operator < (node b) const {
		return w>b.w;
	}
};
vector<node> s[N];
int id[N];
int m;
#define add(x,y,z) s[x].push_back(node{y,z});
struct SEG{
	#define ls(p) (p<<1)
	#define rs(p) (p<<1|1)
	#define mid (l+r>>1)
	void build(int p,int l,int r) {
		if(l==r) {
			id[l]=p;
			s[p].push_back(node{p+m,0});
			s[p+m].push_back(node{p,0});
			return ;
		}
		add(p,ls(p),0); //下 
		add(p,rs(p),0);
		add(ls(p)+m,p+m,0);
		add(rs(p)+m,p+m,0);
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		return ;
	}
	void insert(int p,int l,int r,int nl,int nr,int k,int w,int typ) {
		if(nl<=l&&r<=nr) {
			if(typ==1) { //区间连单点 
				add(p+m,k,w);
			}else{
				add(k+m,p,w);
			} 
			return ;
		}
		if(nl<=mid) insert(ls(p),l,mid,nl,nr,k,w,typ);
		if(mid<nr) insert(rs(p),mid+1,r,nl,nr,k,w,typ);
		return ;
	}
}t;
priority_queue<node> q;
bool vis[N];
int d[N];
void dij(int st){
//	cout<<st<<endl;
	memset(d,0x3f,sizeof d);
	q.push(node{st,0});
	d[st]=0;
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;	
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d[y]>d[x]+w) {			
				d[y]=d[x]+w; 
				q.push(node{y,d[y]});
			}
		}
	}
}
signed main(){
	//fil();
	int n=read(),q=read(),st=read();
	m=6e5;
	t.build(1,1,n);
	for(int i=1;i<=q;i++) {
		int op=read(),v=read();
		if(op==1) {
			int u=read(),w=read();
			s[id[v]].push_back(node{id[u],w}); 
		}else{
			int l=read(),r=read(),w=read();
			t.insert(1,1,n,l,r,id[v],w,(op)%2);
		}
	} 
	dij(id[st]);
	for(int i=1;i<=n;i++) {
		printf("%lld ",(d[id[i]]>(1e18))?-1:d[id[i]]);
	}
	return 0;
}

