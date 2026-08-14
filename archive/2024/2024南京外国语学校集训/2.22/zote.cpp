#include <bits/stdc++.h>
#define ll long long
#define int ll
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("ex_zote2_new.in","r",stdin);
//	freopen("zote.out","w",stdout);
}
const int N=6e5+505,M=1e7+105,mod=998244353;
ll dp[N],a[N];
int prime[M],p[M];
int calc_phi(int x){
	if(x==1) return 0;
	int res=x;
	for(int i=2;1ll*i*i<=1ll*x;i++) {
		if(x%i!=0) continue;
		res=res/i*(i-1);
		while(x%i==0) x/=i;
	}
	if(x>1) {
		res=res/x*(x-1);
	}
	return res;
}
int phi[N];
int tag;
ll ksm(ll a,ll b,ll p){
	if(b<0) return 1;
	if(a==0) return 0;
	if(b==0) return 1ll%p;
	if(b==1) return a%p;
	ll s=ksm(a,b/2ll,p);
	s=s*s%p*(b%2ll?a:1ll)%p;
	return s%p;
}
//ll calc(ll x,ll n,ll ct) {
//	if(phi[ct]==1) return 0;
//	if(x>n) return 1;
//	return ksm(a[x],calc(x+1,n,ct+1)%phi[ct+1],phi[ct]);
//}
ll c(int x,int n,int p) {
	if(p==0) return 0;
	if(x>n) return 1;
	int k=calc_phi(p);
}
ll calc(ll x,ll n,ll p) {
	int res=a[n];
	int tag=0;
	for(int i=n;i>=x+2;i--) {
		int temp=res;
		res=1;
		if(a[i-1]==1) continue;
		for(int j=1;j<=temp;j++) {
			res=res*a[i-1];
			if(res>=phi[p]) {
				tag=1;
				break;
			}	

		}
		if(tag) break;
	}
	if(phi[p]==1) return 0;
	int k=phi[p+1];
	if(x==n+1) return 1;
	int t=calc(x+1,n,p+1);
	return ksm(a[x],t+tag*k,phi[p]);
}
ll pre[N],sum[N];
signed main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	p[1]=1;
	int cnt=0;
	int x=calc_phi(mod);
	int tot=0;
	phi[0]=998244353;
	while(x) {
		phi[++tot]=x;
		x=calc_phi(x);
	}
	cout<<tot<<endl;
	for(int i=1;i<=n;i++) {
		pre[i]=calc(i,n,0)*ksm(2,i-2,mod)%mod;
	}
	ll ans=0;
	for(int i=1;i<=n;i++) {
		(dp[i]=dp[i-1]+a[i]*ksm(2,i-2,mod)%mod)%=mod;
		sum[i]=((sum[i-1]%mod+pre[i]%mod)%mod+dp[i-1]%mod)%mod;
		for(int j=max(1ll,i-31);j<=i-1;j++) {
			dp[i]+=((calc(j,i,0)%mod*ksm(2,j-2,mod)%mod)+dp[j-1]%mod)%mod;
			dp[i]%=mod;
		}
		dp[i]+=sum[max(1ll,i-31)-1];
	}
	cout<<dp[n]<<endl;
	return 0;
}
