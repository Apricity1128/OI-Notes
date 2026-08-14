#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("nnntxdy.in","r",stdin);
	freopen("nnntxdy.out","w",stdout);
}
const int N=17,M=215,mod=998244353;
int c[N],a[N];
int n,m;
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;  
	return s;
}
int dp[N][M];
int b[M];
int res;
void dfs(int len,int sum,int tot) {
	if(sum>m) return ;
	if(len==n) {
		memset(dp,0,sizeof dp);
		memset(b,0,sizeof b);
		dp[0][0]=1;
		for(int i=1;i<=n;i++) {
			if(c[i]==0) {
				for(int j=0;j<=m;j++) {
					for(int k=0;k<a[i]&&j-k>=0;k++) {
						(dp[i][j]+=dp[i-1][j-k])%=mod;
					}
				}
			}else{
				for(int j=a[i]+1;j<=m;j++) {
					(b[j]+=(ksm(m-a[i]+1,mod-2)))%=mod;
				}
				for(int j=0;j<=m;j++) {
					for(int k=0;k<=a[i]&&j-k>=0;k++) {
						(dp[i][j]+=dp[i-1][j-k])%=mod;
					}
				}
			}
		}
		int chushi=m,ans=1;
		for(int j=1;j<=m;j++) {
			chushi=(chushi-b[j]+mod)%mod;
			ans=ans*ksm(chushi,mod-2)%mod;
		}
		ans=ans*dp[n][m]%mod*tot%mod;
		(res+=ans)%=mod;
		return ;
	}
	dfs(len+1,sum,tot);
	c[len+1]=1;
	dfs(len+1,sum+a[len+1],tot+1);
	c[len+1]=0;
}
signed main(){
	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	dfs(0,0,0);
	cout<<res<<endl; 
	return 0;
}
