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
	freopen("ex_rps1.in","r",stdin);
//	freopen("rps.out","w",stdout);
}
const int N=3e5+100;
int dp[N][5],f[N][5],sum[N],a[N][5];
const int mod=998244353;
int ksm(int a,int b){
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s%mod;
}
int ca(int x,int y){
	if(a[x][y]==0) return 0;
//	cout<<sum[x]<<" "<<ksm(3,mod-2)%mod<<endl;
	return ksm(sum[x],mod-2)%mod;
}
signed main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=3;j++) {		//cout<<i<<endl;
			char x;cin>>x;
			if(x=='1') a[i][j]=1,sum[i]++;
//			cout<<a[i][j];
		}
//		cout<<endl;
	}
	dp[0][1]=dp[0][2]=dp[0][3]=1;
	for(int i=1;i<=3;i++) dp[1][i]=ca(1,i);
	for(int i=1;i<=n;i++) {
//		cout<<i<<endl;
	if(i>=2){
		dp[i][1]=dp[i-1][1]*(ca(i,1)+ca(i,2))%mod+dp[i-1][2]*ca(i,1)%mod;dp[i][1]%=mod;
		dp[i][2]=dp[i-1][2]*(ca(i,2)+ca(i,3))%mod+dp[i-1][3]*ca(i,2)%mod;dp[i][2]%=mod;
		dp[i][3]=dp[i-1][3]*(ca(i,1)+ca(i,3))%mod+dp[i-1][1]*ca(i,3)%mod;dp[i][3]%=mod;
	}	
//		cout<<dp[i][1]<<" "<<dp[i][2]<<" "<<dp[i][3]<<endl; 
	}
	f[n+1][1]=f[n+1][2]=f[n+1][3]=1;
	
//	cout<<ca(n,2)<<endl;
//	return 0;
	f[n][1]=ca(n,2)+ca(n,3),f[n][2]=ca(n,1)+ca(n,3),f[n][3]=ca(n,2)+ca(n,1);
	for(int i=n;i>=1;i--) {
		if(i!=n) {
			f[i][1]=f[i+1][1]*(ca(i,2)+ca(i,3))%mod;
			f[i][1]%=mod;
			f[i][2]=f[i+1][2]*(ca(i,1)+ca(i,3))%mod;		f[i][2]%=mod;
			f[i][3]=f[i+1][3]*(ca(i,1)+ca(i,2))%mod;		f[i][3]%=mod;
		}
		cout<<i<<endl;
		for(int j=1;j<=3;j++) cout<<f[i][j]<<" ";
		cout<<endl;
	}
	for(int i=1;i<=n;i++) {
		int ans=0;
		if(a[i][1]==1) ans+=ca(i,1)*(dp[i-1][2])%mod*(f[i+1][3])%mod;
		ans%=mod;
		if(a[i][2]==1) ans+=ca(i,2)*(dp[i-1][3])%mod*(f[i+1][1])%mod;	
		ans%=mod;
		if(a[i][3]==1) ans+=ca(i,3)*(dp[i-1][1])%mod*(f[i+1][2])%mod;
		printf("%lld ",ans%mod);
	} 
	return 0;
}

