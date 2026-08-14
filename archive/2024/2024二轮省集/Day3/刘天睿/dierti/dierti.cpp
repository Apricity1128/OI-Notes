#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("dierti.in","r",stdin);
	freopen("dierti.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=5e5+505;
int a[N];
struct seg{
	struct tree{
		int val,tag,cnt,maxx;
	}t[N*4];
	#define mid (l+r>>1)
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void push_up(int p) {
		t[p].val=min(t[ls(p)].val,t[rs(p)].val);
		t[p].maxx=max(t[ls(p)].maxx,t[rs(p)].maxx);
		t[p].cnt=0;
		if(t[p].val==t[ls(p)].val) t[p].cnt+=t[ls(p)].cnt; 
		if(t[p].val==t[rs(p)].val) t[p].cnt+=t[rs(p)].cnt;
	}
	void build(int p,int l,int r) {
		t[p].val=0,t[p].tag=0;
		if(l==r) {
			t[p].cnt=a[l];
			t[p].val=0,t[p].tag=0;
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
	}
	void push_down(int p) {
		if(t[p].tag==0) return ;
		t[ls(p)].tag+=t[p].tag,t[rs(p)].tag+=t[p].tag;
		t[ls(p)].val+=t[p].tag,t[rs(p)].val+=t[p].tag;
		t[p].tag=0;
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k) {
		if(nl>nr) return ;
		if(nl<=l&&r<=nr) {
			t[p].val+=k;
			t[p].maxx+=k;
			t[p].tag+=k;
			return ;
		}
		push_down(p);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p].cnt;
		}
		int ans=0;
		push_down(p);
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
	int q1(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p].maxx;
		}
		int ans=0;
//		push_down(p);
		if(nl<=mid) ans=max(q1(ls(p),l,mid,nl,nr),ans);
		if(mid<nr) ans=max(q1(rs(p),mid+1,r,nl,nr),ans);
		return ans;
	}
	int q2(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p].val;
		}
		int ans=1e10;
//		push_down(p);
		if(nl<=mid) ans=min(q2(ls(p),l,mid,nl,nr),ans);
		if(mid<nr) ans=min(q2(rs(p),mid+1,r,nl,nr),ans);
		return ans;
	}
}t;
 
struct point{
	int xa,ya,xb,yb;
}p[N];
struct node{
	int x,l,r,w;
}l[N];
bool cmp(node a,node b) {
	return a.x<b.x;
}
int Y[N],X[N],tot;
void solve(int ll,int r) {
	int cnt=0;
	for(int i=ll;i<=r;i++) {
		l[++cnt]=node{p[i].xa,p[i].ya,p[i].yb,1};
		l[++cnt]=node{p[i].xb,p[i].ya,p[i].yb,-1};
	}
	sort(l+1,l+1+cnt,cmp);
	t.build(1,1,tot);
	int ans=0;
	for(int i=1;i<=cnt;i++) {
		ans+=(Y[tot]-t.query(1,1,tot,1,tot))*(l[i].x-l[i-1].x);
		t.update(1,1,tot,l[i].l+1,l[i].r,l[i].w);
	}
	printf("%lld\n",ans);
} 

int n,m;
signed main() {
	fil();
	int id=read();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		int xa=read(),ya=read(),xb=read(),yb=read();
		p[i]=point{xa,ya,xb,yb};
		X[i]=xa,X[i+n]=xb;
		Y[i]=ya,Y[i+n]=yb;
	}

	sort(X+1,X+1+2*n);sort(Y+1,Y+1+2*n);
	tot=unique(Y+1,Y+1+2*n)-Y-1;
	for(int i=1;i<=n;i++) p[i].ya=lower_bound(Y+1,Y+1+tot,p[i].ya)-Y,p[i].yb=lower_bound(Y+1,Y+1+tot,p[i].yb)-Y;
	for(int i=1;i<=tot;i++) a[i]=Y[i]-Y[i-1];
	for(int i=1;i<=m;i++) {
		int l=read(),r=read();
		solve(l,r);
	} 
	return 0;
}

