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
	freopen("ex_flip4.in","r",stdin);
	freopen("flip.out","w",stdout);
}
const int N=1e4+5;
int a[N],dp[N][N],n,ans[N];

signed main() {
	fil();
//	memset(ans,-0x3f,sizeof ans);
	n=read();
//	init();
	n=10000;
	for(int i=1;i<=n;i++) a[i]=read();
//	ans[0]=0;
	for(int i=1;i<=n;i++) {
		dp[i][0]=dp[i-1][0]+a[i];
		ans[0]=max(ans[0],dp[i][0]);
		for(int j=1;j<=n;j++) {
			dp[i][j]=max(dp[i-1][j-1]-a[i],dp[i-1][j]+a[i]);
			ans[j]=max(ans[j],dp[i][j]);
		} 
//		cout<<i<<"\n";
//		int pre=1e18; 
//		for(int j=1;j<=n;j++) {
//			if(dp[i][j]-dp[i][j-1]<=pre) {
//				pre=dp[i][j]-dp[i][j-1];
//			}else{
//				return 114514;
//			} 
//		}
	}
	for(int i=0;i<=n;i++) cout<<ans[i]<<" ";
	return 0;
}

