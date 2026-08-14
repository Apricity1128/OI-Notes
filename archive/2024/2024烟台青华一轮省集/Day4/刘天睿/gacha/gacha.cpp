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
	freopen("gacha.in","r",stdin);
	freopen("gacha.out","w",stdout);
}
const int N=5e3+5;
int dp[N][N];
int mod,n,m;
int ksm(int a,int b) {
	if(b==0) return 1%mod;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
int fac[N],g[N],iv[N],f[N],h[N],mi[N];
int binom(int n,int m) {
	if(m<=0) return 1;
	return fac[n]*iv[n-m]%mod*iv[m]%mod;
}
int inv(int x) {
	return ksm(x,mod-2);
}
signed main() {
	fil();
	n=read(),m=read(),mod=read();
	fac[0]=iv[0]=mi[0]=1%mod;int B=1000;
	for(int i=1;i<=B;i++) {
		mi[i]=mi[i-1]*2%mod;
		fac[i]=fac[i-1]*i%mod;
		iv[i]=ksm(fac[i],mod-2)%mod;
	}
	dp[0][0]=1;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=i;j++) {
			dp[i][j]+=
		}
		dp[i][i]=dp[i-1][i-1]*(n-i+1)%mod*inv(n)%mod;
		for(int j=i-1;j>=0;j--) {
			int p=inv(n-i+j)%mod;
			
			dp[i][j]=((j+1)*p%mod*dp[i][j+1]%mod+(n-i+1)*p%mod*dp[i-1][j-1]%mod)%mod;
			
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		ans+=dp[n][i]*i%mod;
		ans%=mod;
	}
	cout<<ans<<endl;
	return 0;
}
