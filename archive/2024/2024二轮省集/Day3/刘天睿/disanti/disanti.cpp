#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("disanti.in","r",stdin);
	freopen("disanti.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int mod=1e9+7,N=350;
char c[N];
int a[N][N];
int dp[N];
int n,m;
int work1() {
	memset(dp,0,sizeof dp);
	dp[0]=1;
	for(int i=1;i<=m;i++) {
		int cnt0=0,cnt1=0;
		for(int j=i;j>=1;j--) {
			cnt0+=(a[1][j]==0),cnt1+=(a[1][j]==1);
			if(cnt0==0||cnt1==0) {
				dp[i]+=dp[j-1];
				dp[i]%=mod;
			}
		}
	}
	return dp[m];
} 

signed main() {
	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",c+1);
		for(int j=1;j<=m;j++) {
			if(c[j]=='0') a[i][j]=0;
			else a[i][j]=1;
//			cout<<a[i][j];
		}
//		cout<<endl;
	}
	if(n==1) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) {
				a[i][j]=1-a[i][j];
				printf("%lld ",work1());
				a[i][j]=1-a[i][j];
			}
			printf("\n");
		}
		return 0;
	}

	return 0;
}

