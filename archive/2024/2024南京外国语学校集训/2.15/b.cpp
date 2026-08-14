#include <bits/stdc++.h>
#define ll long long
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
	freopen("probability.in","r",stdin);
	freopen("probability.out","w",stdout);
}
const int mod=998244353;
ll ksm(ll a,ll b){
	if(b==1) return a;
	ll s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
const int N=2e7+500; 
int fac[N],inv[N];
ll binom(int n,int m) {
	if(n<m) return 0;
	return 1ll*fac[n]*inv[m]%mod*inv[n-m]%mod;
}
signed main(){
	fil();
	ll n=read(),m=read(),k=read();
	fac[0]=inv[0]=1;
	for(int i=1;i<=n+m;i++) fac[i]=1ll*fac[i-1]*i%mod;
	inv[n+m]=ksm(fac[n+m],mod-2)%mod;
	for(int i=n+m-1;i;i--) inv[i]=1ll*inv[i+1]*(i+1)%mod;
//	cout<<inv[1]<<endl;
	int x=0;
//	cout<<binom(5,3)<<endl;
	for(int i=1;i<=n&&i*k<=m;i++) {
		x=(x+binom(n,i)*binom(m+n-1-i*k,n-1)%mod*((i%2)?1:-1)+mod)%mod;
//		cout<<x<<endl;
	}
//	cout<<x<<endl;
	cout<<x*ksm(1ll*n*binom(n-1+m-k,n-1)%mod,mod-2)%mod<<endl;
	//fil();
	return 0;
}

