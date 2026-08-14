#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("qsort.in","r",stdin);
	freopen("qsort.out","w",stdout);
}
const int N=505; 
#define int long long
int c[N][N],dp[N][N];
signed main(){
	fil();
	int T,q;
	T=read(),q=read();
	c[0][0]=1;
	for(int i=1;i<=500;i++) {
		c[i][0]=1;
		for(int j=1;j<=i;j++) {
			c[i][j]=(c[i-1][j]+c[i-1][j-1])%q;
		}
	}
	for(int i=1;i<=300;i++) dp[0][i]=dp[1][i]=dp[i][0]=dp[i][1]=1;
	for(int i=2;i<=300;i++) {
		dp[i][0]=dp[i][1]=1;
		for(int j=2;j<=300;j++) {
			for(int h=0;h<i;h++) {
				dp[i][j]=(dp[i][j]+(c[i-1][h]*dp[h][j-1]%q*dp[i-h-1][j-1]%q)%q)%q;
			}
//			cout<<dp[i][j]<<" ";
		}
//		cout<<endl;
	}
while(T--) {
	int n=read(),k=read();	

	
	cout<<dp[n][k]<<endl;
}
	return 0;
}

