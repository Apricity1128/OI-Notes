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
	freopen("walk.in","r",stdin);
	freopen("walk.out","w",stdout);
}
const int N=2020;
int dp[12][N];
int t[12];
void work() {
	int m=read();
	for(int i=0;i<=m;i++) {
		t[i]=read();
	}
	dp[0][0]=1;
	for(int i=1;i<=m;i++) {
		for(int j=0;j<=t[0];j++) {
			for(int k=0;k<=t[i]&&j-k>=0;k++) {
				dp[i][j]=(dp[i][j]+dp[i-1][j-k])%2;
			}
		}
	}
	int sum=0;
	for(int i=0;i<=t[0];i++) {
		if(dp[m][i]==1) {
			sum++;
		}
	}
	cout<<sum<<'\n';
}
signed main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}
