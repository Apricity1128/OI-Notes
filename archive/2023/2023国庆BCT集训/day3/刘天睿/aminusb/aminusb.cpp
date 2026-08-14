#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("aminusb.in","r",stdin);
	freopen("aminusb.out","w",stdout);
}
const int mod=998244353,N=5e5+50;
int ksm(int a,int b){
	if(b==1) return a;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int a[N],dp[N];
signed main(){
//	fil();
	int ny=ksm(2,mod-2)%mod;
int T=read();
while(T--) {
	int n=read();
	if(n==1) {
		for(int i=1;i<=n;i++) a[i]=read(),dp[i]=0;
		cout<<a[1]%mod<<endl;
	}else{
		for(int i=1;i<=n;i++) a[i]=read(),dp[i]=0;
	dp[2]=(a[1]-a[2]+mod)%mod;
	for(int i=3;i<=n;i++) {
		dp[i]=((dp[i-1]+a[i])%mod*ny%mod+(dp[i-1]-a[i]+mod)*ny%mod+mod)%mod;
	}
	printf("%lld\n",dp[n]%mod);
	}
	
} 
	return 0;
}

