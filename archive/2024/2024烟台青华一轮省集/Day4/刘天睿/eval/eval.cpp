#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("eval1.in","r",stdin);
	freopen("eval.out","w",stdout);
}
int mod;
int ksm(int a,int b) {
	if(b==0) return 1%mod;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
const int N=1e5+500,B=1e5+5;
int fac[N],inv[N],g[N],f[N],h[N],mi[N];
int binom(int n,int m) {
	return fac[n]*inv[n-m]%mod*inv[m]%mod;
}
signed main() {
	fil();
	int T=read();
	mod=read();
	fac[0]=inv[0]=mi[0]=1%mod;
	for(int i=1;i<=B;i++) {
		mi[i]=mi[i-1]*2%mod;
		fac[i]=fac[i-1]*i%mod;
		inv[i]=ksm(fac[i],mod-2)%mod;
	}
	int B=3010;
	f[0]=1;
	for(int i=1;i<=B;i++) {
		f[i]=2*f[i-1]%mod+binom(2*i+1,i);f[i]%=mod;
	}
	while(T--) {
		int n=read();printf("%lld\n",f[n]);
	} 
	return 0;
}
