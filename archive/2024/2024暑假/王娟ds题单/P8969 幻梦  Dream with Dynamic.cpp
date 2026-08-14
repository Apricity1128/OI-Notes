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
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid ((l+r)>>1)
const int N=3e5+500;
struct tree{
	int val,t1,t2,b;
	int f[70];
}a[N*4];
const int V=64;
void down(int p,int t1,int t2) {
	if(t2) {
		for(int i=0;i<=64;i++) {
			a[p].f[i]=__builtin_popcount(a[p].f[i]+a[p].b);
		}	
		a[p].b=t1,a[p].t1=t1,a[p].t2=1;
		return ;
	}
	a[p].b+=t1;
	a[p].t1+=t1;return ;
}
void push_down(int p) {
	down(ls(p),a[p].t1,a[p].t2);down(rs(p),a[p].t1,a[p].t2);
	a[p].t1=a[p].t2=0;
}
void update(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		down(p,k,0); return ;
	}
	push_down(p);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	return ;
}
void modify(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		down(p,0,1);return ;
	}
	push_down(p);
	if(nl<=mid) modify(ls(p),l,mid,nl,nr);
	if(mid<nr) modify(rs(p),mid+1,r,nl,nr);
	return ;
}
int s[N]; 
int query(int p,int l,int r,int x) {
	if(l==r) {
		return a[p].f[0]+a[p].b;
	}
	push_down(p);
	if(x<=mid) return query(ls(p),l,mid,x);
	else return query(rs(p),mid+1,r,x);
}
signed main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		s[i]=read();
		update(1,1,n,i,i,s[i]);
	}
	for(int i=1;i<=m;i++) {
		char c;cin>>c;
		if(c=='A') {
			int l=read(),r=read(),x=read();
			update(1,1,n,l,r,x);
		}
		if(c=='P') {
			int l=read(),r=read();
			modify(1,1,n,l,r);
		}
		if(c=='J') {
			int p=read();
			printf("%lld\n",query(1,1,n,p));
		}
		if(i>=2) {
			for(int j=1;j<=n;j++) {
			cout<<a[1].f[0]<<" ";
		}
		cout<<endl<<endl;
		}
	}
	return 0;
}
/*
4 8
1 2 1 2
A 1 4 2
P 1 4
A 1 4 2
P 1 4
J 2
J 2
J 3
J 4
*/
