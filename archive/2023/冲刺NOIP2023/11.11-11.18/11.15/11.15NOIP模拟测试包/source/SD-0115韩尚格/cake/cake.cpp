#include<iostream>
using namespace std;
const int N=4e3+5;
int n;
long long a[N],dp[N][N],ans;
int main(){
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		a[i+n]=a[i];
		dp[i][i]=dp[i+n][i+n]=a[i];
	}
	for(int i=1;i<2*n;i++) dp[i][i+1]=min(a[i],a[i+1]);
	for(int l=2;l<n;l++){
		for(int i=1;i+l<=2*n;i++){
			int j=i+l;
			if(l%2==0) dp[i][j]=max(dp[i+1][j]+a[i],dp[i][j-1]+a[j]);
			else{
				if(a[i]>a[j]) dp[i][j]=dp[i+1][j];
				else dp[i][j]=dp[i][j-1];
			}
		}
	}
	for(int i=1;i<=n+1;i++) ans=max(ans,dp[i][i+n-1]);
	cout<<ans<<"\n";
	return 0;
}
