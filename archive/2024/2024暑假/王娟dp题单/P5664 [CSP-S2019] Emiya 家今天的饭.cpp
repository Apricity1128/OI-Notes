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
const int N=110,M=2e3+50;
int a[N][M],sum[N],ans=1;
int dp[N][N*2];
const int mod=998244353;
signed main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) a[i][j]=read(),(sum[i]+=a[i][j])%=mod;
		ans=(ans*(sum[i]+1)%mod);
	}
	int delta=n;
	for(int lie=1;lie<=m;lie++) {
		memset(dp,0,sizeof dp);
		dp[0][delta]=1;
		for(int i=1;i<=n;i++) {
			for(int j=0;j<=2*n+1;j++) {
				dp[i][j]=dp[i-1][j];
				if(j>=1)dp[i][j]+=dp[i-1][j-1]*(sum[i]-a[i][lie])%mod;
				if(j<=2*n) dp[i][j]+=dp[i-1][j+1]*a[i][lie]%mod;
				dp[i][j]%=mod;
				if(i==n) {
					if(j<delta) ans=(ans-dp[i][j]+mod)%mod;
				}
//				for(int k=0;k<=n;k++) {
//					if(j>=1) dp[i][j][k]=dp[i-1][j-1][k]*(sum[i]-a[i][lie])%mod;
//					if(k>=1) dp[i][j][k]+=dp[i-1][j][k-1]*a[i][lie]%mod;
//					dp[i][j][k]+=dp[i-1][j][k];
//					dp[i][j][k]%=mod;
//					if(i==n) {
//						if(k>j) ans=(ans-dp[i][j][k]+mod)%mod;
//					}
//				}
			}
		}
	}
	cout<<(ans-1+mod)%mod<<endl;
	return 0;
}

