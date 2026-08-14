#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define ll long long
const int N=1e5+100;
//s=1/n*\sum(a_i-_a)^2=1/n*(\sum a_i^2-2a_i*a(ba)+a(ba)^2)
ll a[N];
int n,m;
const int mod=1e9+7;
struct SEG{
	ll tsum[4*N],tag[4*N],tfsum[4*N]; 
	#define ls(x) (x<<1ll)
	#define rs(x) (x<<1ll|1ll)
	#define MID int mid=(l+r)>>1ll;
	void push_up(int p){
		tsum[p]=tsum[ls(p)]+tsum[rs(p)];
		tfsum[p]=tfsum[ls(p)]+tfsum[rs(p)];
	}
	void build(int p,int l,int r){
		if(l==r){
			tsum[p]=a[l];
			tfsum[p]=a[l]*a[l];
			return  ;	
		}
		int mid=l+r>>1;
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
		return ;
	}
	void push_down(int p,int l,int r){
		MID;
		if(tag[p]==0) return ;
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];		
		tfsum[ls(p)]+=(tag[p]*tag[p]*(mid-l+1)+2*tag[p]*tsum[ls(p)]);
		tfsum[rs(p)]+=(tag[p]*tag[p]*(r-mid)+2*tag[p]*tsum[rs(p)]);
		tsum[ls(p)]+=tag[p]*(mid-l+1);
		tsum[rs(p)]+=tag[p]*(r-mid);
		tag[p]=0;
		return ;
	}
	ll query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tfsum[p];
		}
		push_down(p,l,r);
		MID;
		ll ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
	ll query2(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tsum[p];
		}
		push_down(p,l,r);
		MID;
		ll ans=0;
		if(nl<=mid) ans+=query2(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query2(rs(p),mid+1,r,nl,nr);
		return ans;
	}
	void update(int p,int l,int r,int nl,int nr,ll k){
		if(nl<=l&&r<=nr) {
			tag[p]+=k;
			tfsum[p]+=(k*k*(r-l+1)+2*k*tsum[p]);
			tsum[p]+=k*(r-l+1);
			return ;
		}
		push_down(p,l,r);
		MID;
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
};	SEG t;
int read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
void print(int a,int b){
	int x=__gcd(a,b);
	printf("%lld/%lld\n",a/x,b/x);
	return ;
}
ll qsm(ll a,ll b){
	if(b==1) return a;
	ll s=qsm(a,b/2);
	s=s*s;
	if(b%2==1) s=s*a;
	return s; 
}

signed main(){
//	t.init();
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];//a[i]=read();
	t.build(1,1,n);
	for(int i=1;i<=m;i++) {
		int opt=read(),l=read(),r=read();
		if(opt==1) {
			ll k;
			cin>>k;
			t.update(1,1,n,l,r,k);
		}else if(opt==3){
			ll t2=t.query2(1,1,n,l,r),len=(r-l+1),t1=t.query(1,1,n,l,r);
			print(t1*len-t2*t2,len*len);			
//			ll s2=2*t2*aba%mod;
//			ll sum=(t1-s2+aba*aba%mod*len%mod)*qsm(len,mod-2)%mod;			
//			printf("%lld\n",sum);
		}else{
			ll t2=t.query2(1,1,n,l,r),len=(r-l+1),t1=t.query(1,1,n,l,r);
			print(t2,len);
//			ll aba=t2*qsm(len,mod-2)%mod;
		}
	}
	return 0;
}
/*
5 3
13 23 12 44 55
1 1 5
0
2 1 5
*/
