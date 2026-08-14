#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int inf=1e12+5;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("xor.in","r",stdin);
	freopen("xor.out","w",stdout);
}
const int N=142;
int a[N],b[N],dp[N][N];
int l,r,n,x;
namespace sub1 {
	void work() {
		memset(dp,-0x3f,sizeof dp);
		dp[0][0]=1;
		for(int i=1;i<=n;i++) {
			for(int s=0;s<=128;s++) {
				for(int j=l;j<=r;j++) dp[i][s]=max(dp[i][s],dp[i-1][s^j]+j);
			}
		}
		if(dp[n][x]>=0) cout<<dp[n][x]<<"\n";
		else puts("-1");
	}
}
namespace sub2{
	void work() {
		memset(dp,0,sizeof dp);
		for(int i=0;i<=30;i++) {
			a[30-i+1]=((x&(1<<i))?1:0);
			b[30-i+1]=((r&(1<<i))?1:0);
		}
		for(int i=1;i<=31;i++) cout<<a[i];
		cout<<"\n";
		for(int i=1;i<=31;i++) cout<<b[i];
		cout<<"\n";
		for(int i=1;i<=n;i++) dp[0][i]=-inf;
		memset(dp,-0x3f,sizeof dp);
		dp[0][0]=0;
		for(int i=1;i<=31;i++) {
			for(int j=0;j<=n;j++) { //no lim
				int lim=b[i];int haslim=n-j;
				int base=1ll<<(31-i);
				if(a[i]==0) {
					if(b[i]==0) {
						puts("case1");
						//oushu 1,has lim only 0
						int t=j;if(j%2==1) t--;
						dp[i][j]=max(dp[i][j],dp[i-1][j]+base*t);
					}else {
						puts("case2");
						//oushu 1,has lim can 0 or 1
						int t=n;if(n%2==1) t--;
						for(int k=0;k<=j;k++) {
							dp[i][j]=max(dp[i][j],dp[i-1][k]+base*t);
						}
					}
				}else {
					if(b[i]==1) {
						puts("case3");
						//jishu 1,has lim only 0
						int t=j;
						if(t%2==0) t--;
						if(t>=0) dp[i][j]=max(dp[i][j],dp[i-1][j]+base*t);
						else dp[i][j]=-inf;
					}else {
						puts("case4");
						//jishu 1,has lim can 0 or 1
						int t=n;
						if(t%2==0) t--;
						for(int k=0;k<=j;k++) {
							dp[i][j]=max(dp[i][j],dp[i-1][k]+base*t);
						}
					}
				}
				cout<<dp[i][j]<<" ";
			}
			cout<<"\n";
		}
		int ans=0;
		for(int i=1;i<=n;i++) {
			ans=max(ans,dp[31][i]);
		}
		cout<<ans<<'\n';
	}
}
void work() {
	n=read(),l=read(),r=read(),x=read();
	sub1::work();
}
signed main(){
	fil();
	int T=read();while(T--) work();
	return 0;
}