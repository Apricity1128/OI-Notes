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
const int mod=1e9+7;
const int N=3e6+5;
int fac[N],inv[N];
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
int binom(int n,int m) {
	if(m<0||n<m) return 0;
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
signed main(){
//	fil();
	int n=read(),m=read();
	int l=-m-2,r=1;
	int _n=n+m+1,_m=n;
	inv[0]=1,fac[0]=1;
	for(int i=1;i<=N-100;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;	
	int ans=0;
	for(int i=-1000000;i<=N;i++) {
		if(_n-i*(r-l)+r>(_n+_m)) continue;
		if(_n-i*(r-l)<0) break;
		ans+=binom(_n+_m,_n-i*(r-l))-binom(_n+_m,_n-i*(r-l)+r);
		ans=(ans+mod)%mod;
	}
	cout<<ans<<endl;
	
	return 0;
}

