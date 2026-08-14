#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("chfran.in","r",stdin);
	freopen("chfran.out","w",stdout);
}
const int N=3e5+500;
struct node{
	int l,r;
}s[N];
bool cmp(node a,node b){
	return a.l<b.l;
}
int n;
struct dsu{
	int f[N],siz[N];
	void init() {
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=1;
	}
	int find(int x) {
		if(f[x]==x) return x;
		else return f[x]=find(f[x]);
	}
	void merge(int x,int y){
		int u=find(x),v=find(y);
		if(u==v) return ;
		if(siz[u]<siz[v]) swap(u,v);
		f[v]=u;
		siz[u]+=siz[v];
		return ;
	}
}d;
struct SEG{
	int tree[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	void push_up(int p) {
		tree[p]=tree[ls(p)]+tree[rs(p)];
	}
	void init(int p,int l,int r){
		tree[p]=0;
		if(l==r) return ;
		init(ls(p),l,mid);init(rs(p),mid+1,r);
	}
	void modify(int p,int l,int r,int x,int k) {
		if(l==r) {
			tree[p]+=k;
			return ;
		}
		if(x<=mid) modify(ls(p),l,mid,x,k);
		else modify(rs(p),mid+1,r,x,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nr<nl) return 0;
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
}t;
void bfs(){
	
} 
int b[N];
signed main(){
	fil();
	int T=read();
while(T--) {
	int n=read();
	for(int i=1;i<=n;i++) {
		s[i].l=read(),s[i].r=read();
		b[i]=s[i].l,b[i+n]=s[i].r;
	}
	sort(b+1,b+1+2*n);
	int tot=unique(b+1,b+1+2*n)-b-1; 
	for(int i=1;i<=n;i++) {
		s[i].l=lower_bound(b+1,b+1+tot,s[i].l)-b;
		s[i].r=lower_bound(b+1,b+1+tot,s[i].r)-b;
	}
	sort(s+1,s+1+n,cmp);
	t.init(1,1,tot);
	int maxr=0;
	int ans=1e18;
	for(int i=1;i<=n;i++) {
		if(t.query(1,1,tot,1,s[i].l-1)==0) {
			t.modify(1,1,tot,s[i].r,1);continue;
		}	
		ans=min(ans,t.query(1,1,tot,s[i].l,tot));
		t.modify(1,1,tot,s[i].r,1);
	}
	if(ans>=(1e9)) printf("-1\n");
	else printf("%lld\n",ans);//cout<<ans<<endl;
}
	
	return 0;
}


