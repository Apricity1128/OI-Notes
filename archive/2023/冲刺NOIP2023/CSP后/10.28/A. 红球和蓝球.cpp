#include <bits/stdc++.h>
#define int long long
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ball.in","r",stdin);
	freopen("ball.out","w",stdout);
}
const int N=3155,mod=1e9+7;
int inv[N],fac[N];
int ksm(int a,int b){
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1ll) s=s*a%mod;
	return s;
}
void init() {
	fac[0]=inv[0]=1;
	for(int i=1;i<=3000;i++) {
		fac[i]=fac[i-1]*i%mod;
		inv[i]=ksm(fac[i],mod-2)%mod;
	}
}
int C(int n,int m){
	if(n<m) return 0;
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
signed main(){
	fil();
	int n=read(),k=read();
	init();
	for(int i=1;i<=k;i++) {
		//i=1: n-k个球放 2 个 盒子，可以为空 
		//i=2  n-k-1个球 3个盒子，可以为空
		//i=3  n-k-2个球放4个盒子，可以为空
		ll ans=C(k-1,i-1)*C(n-k+1,i)%mod;
		printf("%lld\n",ans);
	} 
	return 0;
}

