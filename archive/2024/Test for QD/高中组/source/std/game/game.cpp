#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=2e5+500;
struct seg{
	struct tree{
		int val,tag;
	}t[N*4];
	#define mid (l+r>>1)
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void push_up(int p) {
		t[p].val=min(t[ls(p)].val,t[rs(p)].val);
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
			t[p].tag+=k;
			return ;
		}
		push_down(p);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nr<nl) return 1e12;
		if(nl<=l&&r<=nr) {
			return t[p].val;
		}
		push_down(p);
		int ans=1e12;
		if(nl<=mid) ans=min(query(ls(p),l,mid,nl,nr),ans);
		if(mid<nr) ans=min(query(rs(p),mid+1,r,nl,nr),ans);
		return ans;
	}
	void modify(int p,int l,int r,int x,int k) {
		if(l==r) {
			t[p].val=k;
			return ;
		}
		push_down(p);
		if(x<=mid) modify(ls(p),l,mid,x,k);
		else modify(rs(p),mid+1,r,x,k);
		push_up(p); 
	}
}t,t2,t3;
int a[N];
const int inf=1e12;
signed main() {
	fil();
	int n=read(),m=read();
	int x=1,y=n;
	for(int i=1;i<=m;i++) {
		a[i]=read();
	}
	for(int i=1;i<=n;i++) {
		if(i!=x&&i!=y) {
			t.update(1,1,n,i,i,inf);
			t2.update(1,1,n,i,i,inf);	
			t3.update(1,1,n,i,i,inf);
		}else if(i==x){
			t.update(1,1,n,i,i,abs(a[1]-y));
			t2.update(1,1,n,i,i,abs(a[1]-y)+i);
			t3.update(1,1,n,i,i,abs(a[1]-y)-i);
		}else if(i==y) {
			t.update(1,1,n,i,i,abs(a[1]-x));
			t2.update(1,1,n,i,i,abs(a[1]-x)+i);
			t3.update(1,1,n,i,i,abs(a[1]-x)-i);
		} 
	}
	
	for(int i=2;i<=m;i++) {
		int x=t3.query(1,1,n,1,a[i])+a[i];
		x=min(x,t2.query(1,1,n,a[i]+1,n)-a[i]);
		t.modify(1,1,n,a[i-1],x);
		t2.modify(1,1,n,a[i-1],x+a[i-1]);
		t3.modify(1,1,n,a[i-1],x-a[i-1]);
		
		t.update(1,1,n,1,a[i-1]-1,abs(a[i]-a[i-1]));
		t2.update(1,1,n,1,a[i-1]-1,abs(a[i]-a[i-1]));
		t3.update(1,1,n,1,a[i-1]-1,abs(a[i]-a[i-1]));		
		
		t.update(1,1,n,a[i-1]+1,n,abs(a[i]-a[i-1]));
		t2.update(1,1,n,a[i-1]+1,n,abs(a[i]-a[i-1]));
		t3.update(1,1,n,a[i-1]+1,n,abs(a[i]-a[i-1]));
	}
	printf("%lld\n",t.query(1,1,n,1,n));
	return 0;
}
