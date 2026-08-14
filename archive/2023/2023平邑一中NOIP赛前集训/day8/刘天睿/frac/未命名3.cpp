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
const int mod=1e9+7;
const int N=1e6+100;
int D[N];
int ksm(int a,int b){
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s;
}
int fac[N],inv[N];
int C(int n,int m) {
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
signed main(){
//	fil();
	D[0]=1;
	D[1]=0,D[2]=1;
	inv[0]=fac[0]=1;
	for(int i=3;i<=N-100;i++) D[i]=(i-1)*(D[i-1]+D[i-2])%mod;
	for(int i=1;i<=N-100;i++) fac[i]=fac[i-1]*i%mod;
	for(int i=1;i<=N-100;i++) inv[i]=ksm(fac[i],mod-2)%mod;
//	cout<<C(5,3)<<endl;
	int T=read();
	while(T--){
		int n=read(),m=read();
		printf("%lld\n",C(n,m)*D[n-m]%mod);
	}
	return 0;
}

