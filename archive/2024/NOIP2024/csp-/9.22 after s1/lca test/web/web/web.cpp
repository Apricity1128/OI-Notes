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
	freopen("web.in","r",stdin);
	freopen("web.out","w",stdout);
}
int n,K,mod;
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
const int N=1e7+5;
int fac[N],ffac[N*2],inv[N];

int binom(int a,int b) {
	return fac[a]*inv[b]%mod*inv[a-b]%mod;
}
namespace sub1{
	const int N=55;
	int dp[N*N][N][N];
	int inv[10];
	int fac(int a,int b) {
		return a*ksm(b,mod-2)%mod;
	}
	void work() {
		inv[2]=ksm(2,mod-2)%mod;
		dp[1][2][1]=1;
		for(int i=1;i<=n*(n-1)/2;i++) {
			for(int j=2;j<=n;j++) {
				int t1=fac((n-j)*(n-j-1)%mod*inv[2]%mod,n*(n-1)/2-i)%mod,t2=fac(j*(n-j),n*(n-1)/2-i);
				int t3=(1-t1-t2+mod*2)%mod;
				for(int k=1;k<=K;k++) {
					dp[i+1][j][k]=(dp[i+1][j][k]+dp[i][j][k]*t3%mod)%mod;
					dp[i+1][j+1][k]=(dp[i+1][j+1][k]+(dp[i][j][k]*t2%mod))%mod;
					dp[i+1][j+2][k+1]=(dp[i+1][j+2][k+1]+ (dp[i][j][k]*t1%mod)%mod)%mod;
				}
			}
		}
		cout<<dp[n*(n-1)/2][n][K]<<endl;return ;
	}
}
int sgn(int x) { return (x&1)?(mod-1):1;};int ans=0;
signed main() {
//	fil();
	n=read(),K=read(),mod=read(); 
	fac[0]=ffac[0]=ffac[1]=1;
	for(int i=1;i<=n;i++) {
		fac[i]=fac[i-1]*i%mod;
	}
	for(int i=2;i<=n*2;i++) ffac[i]=ffac[i-2]*i%mod;
	inv[n]=ksm(fac[n],mod-2);
	for(int i=n;i>=1;i--) {
		inv[i-1]=inv[i]*i%mod;
	}
	int _inv=ksm(ffac[2*n-3],mod-2)%mod;
	if(n<=50) return sub1::work(),0;
	for(int c=K;c<=n/2;c++) {
		ans=(ans+sgn(c-K)*binom(c,K)%mod*binom(n,2*c)%mod*ffac[2*c-1]%mod*ffac[2*n-2*c-3]%mod*_inv%mod)%mod;
	}
	cout<<ans<<endl;
	return 0;
}
