#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("number.in","r",stdin);
	freopen("number.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e6+5;
struct seg{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	struct tree{
		int val,tag,mx;
	}t[N*4];
	void build(int p,int l,int r) {
		t[p].val=t[p].mx=0;
		t[p].tag=-1;
		if(l==r) return ;
		build(ls(p),l,mid);build(rs(p),mid+1,r);
	}
	seg() {
		for(int i=0;i<N*4;i++) t[i].tag=-1;
	} 
	void push_up(int p) {
		t[p].val=t[ls(p)].val+t[rs(p)].val;
		t[p].mx=max(t[ls(p)].mx,t[rs(p)].mx);
	}
	void down(int p,int tag,int len) {
		t[p].mx=tag,t[p].val=tag*len;t[p].tag=tag;
	}
	void push_down(int p,int l,int r) {
		if(t[p].tag==-1) return ;
		down(ls(p),t[p].tag,mid-l+1);
		down(rs(p),t[p].tag,r-mid);
		t[p].tag=-1;
	}
	void upd(int p,int l,int r,int nl,int nr,int k) {
		if(nl>nr) return ;
		if(nl<=l&&r<=nr) {
			down(p,k,r-l+1);
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) upd(ls(p),l,mid,nl,nr,k);
		if(mid<nr) upd(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	int query_pos(int p,int l,int r,int x) {
		if(l==r) return l;
		push_down(p,l,r);
		if(t[ls(p)].mx>=x) return query_pos(ls(p),l,mid,x);
		else if(t[rs(p)].mx>=x) return query_pos(rs(p),mid+1,r,x);
		return -1;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl>nr) return 0;
		if(nl<=l&&r<=nr) {
			return t[p].val;
		}
		push_down(p,l,r);
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
}t1,t2;
int a[N],cnt[N];
void work() {
	int n=read();
	cnt[0]=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();cnt[i]=0;
	}
	cnt[n+1]=0;
	int mex=0;
//	t1.build(1,1,n);build()
	for(int i=1;i<=n;i++) {
		cnt[a[i]]++;
		while(cnt[mex]) {
			mex++;
		}
		t1.upd(1,1,n,i,i,mex);
	}
	t2.upd(1,1,n,1,n,0);
	int ans=t1.query(1,1,n,1,n);
//	cout<<"0:"<<ans<<endl;
	for(int i=1;i<=n-1;i++) {
		//del i
		int p=t1.query_pos(1,1,n,a[i]);
//		cout<<p<<" ";
		if(p!=-1) t1.upd(1,1,n,p,n,a[i]);
		p=t2.query_pos(1,1,n,a[i]);
		if(p!=-1) t2.upd(1,1,n,p,i-1,a[i]);
		t2.upd(1,1,n,i,i,n);
		ans=max(ans,t1.query(1,1,n,i+1,n)+t2.query(1,1,n,1,i));
//		cout<<i<<":"<<t1.query(1,1,n,i+1,n)+t2.query(1,1,n,1,i)<<endl;
	}
	cout<<ans<<endl;
}
signed main() {
//	fil();
	int T=read();
	while(T--) work();
/*
1
6
5 4 3 2 1 0
*/
	return 0;
}

