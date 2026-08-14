#include <bits/stdc++.h>
#define int long long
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
int n;
const int N=5e5+500;
vector<pii>s[N*12];
int d[N*12],vis[N*12];
void add(int u,int v,int w) {
	s[u].push_back(pii(v,w));
}
int tot=4*n;
int id[N];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid ((l+r)>>1)
void build(int p,int l,int r) {
	if(l==r) {
		id[l]=p;
		add(p,p+tot,0);add(p+tot,p,0);
		return ;
	}
	add(p,ls(p),0);add(p,rs(p),0);
	add(ls(p)+tot,p+tot,0);add(rs(p)+tot,p+tot,0);
	build(ls(p),l,mid);build(rs(p),mid+1,r);
}
int base;
void upd(int p,int l,int r,int nl,int nr,int id,int typ) {
	if(nl<=l&&r<=nr) {
		if(typ==0) add(id,p,0);
		else add(p+base,id,0);
		return ;
	}	
	if(nl<=mid) upd(ls(p),l,mid,nl,nr,id,typ);
	if(mid<nr) upd(rs(p),mid+1,r,nl,nr,id,typ);
}
void ad(int a,int b,int c,int d) {
	upd(1,1,n,c,d,++tot,0);
	upd(1,1,n,a,b,++tot,1);
	add(tot,tot-1,1);
}
signed main(){
	//fil();
	n=read();
	int m=read(),S=read();
	memset(d,0x3f,sizeof d);
	tot=4*n;
	build(1,1,n);
	tot=8*n;base=4*n;
	for(int i=1;i<=m;i++) {
		int a=read(),b=read(),c=read(),d=read();
		ad(a,b,c,d);
		ad(c,d,a,b);
	}
	deque<int>q;q.push_back(id[S]);
	d[id[S]]=0;
	while(!q.empty()) {
		int x=q.front();q.pop_front();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].fi,w=s[x][i].se;
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;
				if(w==0) q.push_front(y);
				else q.push_back(y);
			}
		}
	}
	for(int i=1;i<=n;i++) {
		cout<<d[id[i]]<<"\n";
	}
	return 0;
}