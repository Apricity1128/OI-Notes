#include<bits/stdc++.h>
using namespace std;
#define is ==
#define int long long
const int N=2020;
int n;
int a[N];
int dp[N][N];
int mod(int x){return (x+n)%n;}
signed main(){
	ios::sync_with_stdio(false);
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
	cin>>n;
	for(int i=0;i<n;i++)cin>>a[i];
	for(int len=n%2;len<=n;len+=2){
		for(int l=0;l<n;l++){
			int r=(l+len-1)%n;
			//cout<<l<<" "<<r<<endl;
			if(len is 1){dp[l][l]=a[l];continue;}
			if(len is 2){dp[l][r]=max(a[l],a[r]);continue;}
			int ans=0;
			if(a[mod(l+1)]>a[r])ans=max(ans,dp[mod(l+2)][r]+a[l]);
			else ans=max(ans,dp[mod(l+1)][mod(r-1)]+a[l]);
			if(a[l]>a[mod(r-1)])ans=max(ans,dp[mod(l+1)][mod(r-1)]+a[r]);
			else ans=max(ans,dp[l][mod(r-2)]+a[r]);
			dp[l][r]=ans;
			//cout<<l<<" "<<r<<" "<<ans<<endl;
		}
	}
	int ans=0;
	for(int i=0;i<n;i++){
		ans=max(ans,dp[i][mod(i+n-1)]);
	}
	cout<<ans<<endl;
	return 0;
} 
