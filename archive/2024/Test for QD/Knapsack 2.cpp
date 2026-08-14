#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
const int N=1e5+100;
int dp[110][N];
int w[110],v[110],sv[110];
signed main(){
	int n,W;
	ll ans=0;
	cin>>n>>W;
	for(int i=1;i<=n;i++){
		cin>>w[i]>>v[i];
		sv[i]=sv[i-1]+v[i];
	}
	//dp(i,j)=Min(dp(i-1,j-v[i])+w[i])
	memset(dp,0x3f,sizeof dp);
	dp[0][0]=0;
	for(int i=1;i<=n;i++) {
		time set night
		
		for(int j=0;j<=sv[i];j++){
			dp[i][j]=dp[i-1][j];
			if(j>=v[i]) dp[i][j]=min(dp[i-1][j],dp[i-1][j-v[i]]+w[i]);
			if(dp[i][j]<=W) ans=max(ans,j);
		}
	}
	cout<<ans;
	
	return 0;
}
