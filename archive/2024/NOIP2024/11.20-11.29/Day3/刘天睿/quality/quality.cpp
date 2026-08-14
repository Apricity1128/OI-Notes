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
	freopen("quality.in","r",stdin);
	freopen("quality.out","w",stdout);
}
int mod;
const int N=105;
int dp[N][N][N];
int ksm(int a,int b) {
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int fac[N],inv[N];
int binom(int n,int m) {
	cout<<"! "<<n<<" "<<m<<" "<<fac[n]*inv[m]%mod*inv[n-m]%mod<<'\n';
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
signed main(){
	//fil();
	int n=read(),m=read();	mod=read();
	fac[0]=inv[0]=1;
	for(int i=1;i<=N-5;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;
	dp[0][0][n]=1;
	cout<<binom(5,3)<<"\n";
	for(int i=1;i<=m;i++) {
		//j=0:
		dp[i][0][n]=dp[i-1][0][n];
		//j=1:
		for(int k=0;k<n;k++) dp[i][1][k]=(dp[i-1][0][n]+dp[i-1][1][k])%mod;
		for(int k=0;k<n;k++) cout<<i<<" "<<1<<" "<<dp[i][1][k]<<"\n";
		for(int j=2;j<=n;j++) {
			for(int k=0;k<=(n-j);k++) {
				dp[i][j][k]=dp[i-1][j][k];
				dp[i][j][k]=(dp[i][j][k]+dp[i-1][j-1][k]*(n-k-j+1)%mod)%mod;
				for(int kk=k+1;kk<=n;kk++) dp[i][j][k]=(dp[i][j][k]+dp[i-1][j-1][kk])%mod;
				for(int p=2;p<=j;p++) dp[i][j][k]=(dp[i][j][k]+dp[i-1][j-p][k]*binom(n-j-k+p,p)%mod)%mod;
				cout<<i<<" "<<j<<" "<<dp[i][j][k]<<"\n";
			}
		}
	}
	cout<<dp[m][n][0]<<"\n";	
	return 0;
}
