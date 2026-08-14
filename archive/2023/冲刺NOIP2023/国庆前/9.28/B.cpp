#include <bits/stdc++.h>

#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int mod=1e9+7;
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod; 
}
const int N=1e5+100;
int dp[N][80];
void fil(){
	freopen("bird.in","r",stdin);
	freopen("bird.out","w",stdout);
}
signed main(){
	fil();
	int n=read(),k=read(),a=read(),b=read();
	dp[1][k/2]=1;
	for(int i=2;i<=n;i++) {
		for(int j=1;j<=k;j++) {
			int r1=0,r2=0;
			if(j<=k-1) r1=dp[i-1][j+1];
			if(j>=2) r2=dp[i-1][j-1];
			dp[i][j]=(dp[i-1][j]+r1+r2)%mod;
		}	
	}
	int ans=0;
	for(int i=2;i<n;i++) {
		for(int j=a+1;j<=b-1;j++) {
			ans+=(dp[i][j]*dp[n-i+1][j])%mod;
			ans%=mod;
		}
	}
	cout<<ans*(ksm((n-2)%mod,mod-2)%mod)%mod;
	return 0;
}

