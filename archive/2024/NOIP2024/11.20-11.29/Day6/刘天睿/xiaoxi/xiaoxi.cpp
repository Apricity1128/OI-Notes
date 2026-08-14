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
	freopen("xiaoxi.in","r",stdin);
	freopen("xiaoxi.out","w",stdout);
}
const int N=2050;
int dp[N][N],n,k,d[N],s[N];
const int inf=1e9+7;
namespace sub1 {
	int solve(int l,int r) {
		if(dp[l][r]<inf) return dp[l][r];
		int cnt=n-(r-l+1);
		cout<<l<<" "<<r<<"\n";
		if(l<r) {
			dp[l][r]=min(dp[l][r],solve(l+1,r)+d[l]*cnt);
			dp[l][r]=min(dp[l][r],solve(r,l+1)+(s[r-1]-s[l-1])*cnt);
		}
		else {
			dp[l][r]=min(dp[l][r],solve(l-1,r)+d[l-1]*cnt);
			dp[l][r]=min(dp[l][r],solve(r,l-1)+(s[l-1]-s[r-1])*cnt);
		}
		return dp[l][r];
	}
	void work() {
		memset(dp,0x3f,sizeof dp);
		n=read();k=read();
		dp[k][k]=0;
		for(int i=1;i<n;i++) {
			d[i]=read();s[i]=s[i-1]+d[i];
		}
		cout<<min(solve(1,n),solve(n,1))<<"\n";
	}
}
signed main(){
	fil();
	sub1::work();
	return 0;
}
