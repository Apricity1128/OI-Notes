#include <bits/stdc++.h>
#define ll long long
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
#define mid (l+r>>1)
const int N=1e6+50;
int t[N*4],a[N]; 
void build(int p,int l,int r) {
	if(l==r) {
		t[p]=a[l];return ;
	}
	build(ls(p),l,mid);
	build(rs(p),mid+1,r);
	t[p]=min(t[ls(p)],t[rs(p)]);
} 
int query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	int ans=1e9;
	if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr));
	if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr));
	return ans;
}
int tag[N*4];
void push_down(int p,int l,int r) {
	if(!tag[p]) return ;
	t[ls(p)]+=tag[p]*(mid-l+1),t[rs(p)]+=tag[p]*(r-mid);
	tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];return ;
} 
void update(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		t[p]+=k*(r-l+1);
		tag[p]+=k;return ;
	}
	push_down(p,l,r);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
//	if(mid<nr)
}
int sum[N],cf[N];
int main(){
	//fil();
	int n=read(),x=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
		sum[i]=sum[i-1]+a[i];
	}	
	build(1,1,n);
	int sum1=0,sum2=0;
	for(int i=1;i<=n-x+1;i++) {
		cf[i]+=cf[i-1]; 
		a[i]+=cf[i];
		if(a[i]==0) continue;
		int p=query(1,1,n,i,i+x-1);
		cout<<i<<" "<<p<<endl;
		cf[i]-=p,cf[i+x]+=p;
//		a[i]-=p;
		sum1++,sum2+=sum[i+x-1]-sum[i-1]-x*p;
	}
	cout<<sum2<<endl<<sum1;
	return 0;
}
