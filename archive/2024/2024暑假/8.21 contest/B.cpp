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
const int N=2e6+500,mod=998244353;
int a[N],tag[N*4];
int t[N*4];
int ksm(int a,int b) {
	if(b==0) return 1;
	a%=mod;
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
void push_up(int p) {
	t[p]=min(t[ls(p)],t[rs(p)]);
}
void push_down(int p) {
	t[ls(p)]+=tag[p],t[rs(p)]+=tag[p];
	tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
	tag[p]=0;
}
void upd(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		t[p]+=k,tag[p]+=k;return ;
	}
	push_down(p); 
	if(nl<=mid) upd(ls(p),l,mid,nl,nr,k);
	if(mid<nr) upd(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
}
int query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	push_down(p);
	int ans=1e9;
	if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr));
	if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr));
	return ans;
}
int s[N];
signed main(){
//	fil();
	int n=read(),k=read(),sum=0;
	for(int i=1;i<=n;i++) a[i]=read(),sum+=a[i],s[i]=s[i-1]+a[i],upd(1,1,n*2,i,i,s[i]);
	for(int i=n+1;i<2*n;i++) a[i]=a[i-n],s[i]=s[i-1]+a[i],upd(1,1,n*2,i,i,s[i]);
	upd(1,1,n*2,n*2,n*2,1e9);
	if(sum<=0) return puts("0"),0;
	vector<int>q;
	int cnt=0;
	for(int i=1;i<=n;i++) {
//		cout<<s[i]<<" ";
		int t=query(1,1,2*n,i,i+n-1);
		if(t>0) {
//			cout<<i<<endl;
			cnt+=t;
			q.push_back(t);
//			cnt++;
		}
		upd(1,1,2*n,i+1,2*n,-a[i]);
	}
//	cout<<cnt<<endl;
	int las=n,len=n;
	for(int i=1;i<=k+1;i++) {
		las=len;
		len=len*cnt%mod;
		cnt=cnt*cnt%mod;
	}
	cout<<len*ksm(las,mod-2)%mod<<endl;
	
	return 0;
}
/*
16 0
1 1 -1 0 1 1 1 -2 1 1 1 -2 1 1 -1 0
*/
/*
8 1
1 1 -2 1 1 -1 0 1
*/
