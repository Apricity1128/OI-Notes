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
	freopen("ex_flip3.in","r",stdin);
//	freopen("flip.out","w",stdout);
}
const int N=5e4+5;
int a[N],dp[N],n,ans[N];
signed main() {
	fil();
	n=read();
//	n=5000;
	for(int i=1;i<=n;i++) a[i]=read();
//	ans[0]=0;	
	for(int i=1;i<=n;i++) {
				
		for(int j=n;j>=1;j--) {
			dp[j]=max(dp[j-1]-a[i],dp[j]+a[i]);
			ans[j]=max(ans[j],dp[j]);
		} 	
		dp[0]=dp[0]+a[i];
		ans[0]=max(ans[0],dp[0]);
	}
	for(int i=1;i<=n;i++) {
		for(int j=n;j>=1;j--) {
			if(a[i]<0) ans
		}
	}
	for(int i=0;i<=n;i++) cout<<ans[i]<<" ";
	return 0;
}

