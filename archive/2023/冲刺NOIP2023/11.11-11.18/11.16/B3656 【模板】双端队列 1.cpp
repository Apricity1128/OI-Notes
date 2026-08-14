#include<bits/stdc++.h>
#define int long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
const int N=1e6+100;
int a[N]; 
int mod,n;
struct SEG{
	struct tree{
		int sum,add,mul;
	}t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid ((l+r)>>1)
	void down(int p,int add,int mul,int l,int r) {
		t[p].add=(t[p].add*mul%mod+add)%mod,t[p].mul=t[p].mul*mul%mod;
		t[p].sum=t[p].sum*mul%mod;
		t[p].sum=(t[p].sum+add*(r-l+1)%mod)%mod;
	}
	void push_down(int p,int l,int r) {
		down(ls(p),t[p].add,t[p].mul,l,mid);
		down(rs(p),t[p].add,t[p].mul,mid+1,r);
		t[p].add=0,t[p].mul=1;
		return ;
	}
	void push_up(int p){
		t[p].sum=(t[ls(p)].sum+t[rs(p)].sum)%mod;
	}
	void build(int p,int l,int r) {
		t[p].mul=1;
		if(l==r) {
			t[p].sum=a[l];
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
	}
	void updateadd(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			down(p,k,1,l,r);
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) updateadd(ls(p),l,mid,nl,nr,k);
		if(mid<nr) updateadd(rs(p),mid+1,r,nl,nr,k);
		push_up(p); 
	}
	void updatemul(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			down(p,0,k,l,r);
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) updatemul(ls(p),l,mid,nl,nr,k);
		if(mid<nr) updatemul(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p].sum;
		}
		int ans=0;
		push_down(p,l,r);
		if(nl<=mid) ans=(ans+query(ls(p),l,mid,nl,nr))%mod;
		if(mid<nr) ans=(ans+query(rs(p),mid+1,r,nl,nr))%mod;
		return ans%mod;
	}
}t;
signed main() {
	//fil();
	n=read();
	int  m=read();
	mod=read();	
	for(int i=1;i<=n;i++) a[i]=read();
	t.build(1,1,n);
//	int m=read();
	for(int i=1;i<=m;i++) {
		int op=read();
		int l=read(),r=read();
		if(op==1) {
			int k=read();
			t.updatemul(1,1,n,l,r,k);
		}
		else if(op==2) {
			int k=read();
			t.updateadd(1,1,n,l,r,k);
		}
		else{
			printf("%lld\n",t.query(1,1,n,l,r)%mod);
		}
	} 
	return 0;
}
/*
7 43000000
1 2 3 4 5 6 7
5
1 2 5 5
3 2 4
2 3 7 9
3 1 3
3 4 7
*/
