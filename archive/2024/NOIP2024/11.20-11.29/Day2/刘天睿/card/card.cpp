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
	freopen("card.in","r",stdin);
	freopen("card.out","w",stdout);
}
const int N=5050;
int dp[N],a[N],b[N];
signed main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read(),b[i]=read();
	}	
	for(int i=1;i<=n;i++) {
		for(int j=n;j>=a[i];j--) dp[j]=max(dp[j],dp[j-a[i]]+b[i]);
	}
	int ans=0;
	for(int i=1;i<=n;i++) ans=max(ans,dp[i]);
	cout<<ans<<"\n";
	return 0;
}
