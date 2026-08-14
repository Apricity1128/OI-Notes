#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
}
//int pre(int x) {
//	if(x-1==0) return n;
//	else return x-1;
//}
//int nxt(int x){
//	if(x==n) return 1;
//	else return x+1;
//}
const int N=4050;
int dp[N][N];
int a[N];
signed main() {
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=n+1;i<2*n;i++) a[i]=a[i-n];
	if(n%2==1)for(int i=1;i<2*n;i++) dp[i][i]=a[i];
	for(int l=2*n-1;l>=1;l--) {
		for(int r=l+1;r<2*n;r++) {
			int len=r-l+1;
			if(len%2==n%2/*???*/) { //选  ??
				dp[l][r]=max(dp[l+1][r]+a[l],dp[l][r-1]+a[r]);
			}else{ //对面回合 
				if(a[l]>a[r]) dp[l][r]=dp[l+1][r];
				else dp[l][r]=dp[l][r-1];
			}
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		ans=max(ans,dp[i][i+n-1]);
	}
	cout<<ans<<endl;
	return 0;
}

