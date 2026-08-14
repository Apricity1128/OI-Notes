#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("kitty.in","r",stdin);
	freopen("kitty.out","w",stdout);
}
const int N=1e5+100;
int a[N],d[N];
struct SEG{
	int tree[N*4],tag[N*4];
	#define ls(p) (p<<1)
	#define rs(p) (p<<1|1)
	#define mid (l+r>>1)
	void push_down(int p,int l,int r) {
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
		tree[ls(p)]+=tag[p]*(mid-l+1),tree[rs(p)]+=tag[p]*(r-mid);
		tag[p]=0;
		return ;
	}
	void push_up(int p){
		tree[p]=tree[ls(p)]+tree[rs(p)];
	}
	void build(int p,int l,int r){
		if(l==r) {
			tree[p]=d[l];
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl>nr) return ;
		if(nl<=l&&r<=nr) {
			tree[p]+=k*(r-l+1),tag[p]+=k;
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		push_down(p,l,r);
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		push_up(p);
		return ans;
	}
}t;
signed main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read(),d[i]=a[i]-a[i-1];
	d[n+1]=0-a[n];
	n++;
	t.build(1,1,n);
	for(int i=1;i<=m;i++) {
		int op=read();
		if(op==1) {
			int l=read(),r=read(),k=read(),d=read();
			//d[l]+k,d[l+1...r]+d,d[r+1]-=(d*(r-l)+k)
			t.update(1,1,n,l,l,k);
			t.update(1,1,n,l+1,r,d); //
			t.update(1,1,n,r+1,r+1,-(d*(r-l)+k));
		}else{
			int p=read();
			printf("%lld\n",t.query(1,1,n,1,p));
		}
	}
	return 0;
}

