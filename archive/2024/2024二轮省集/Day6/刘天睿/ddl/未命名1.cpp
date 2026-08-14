#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("ddl_02.in","r",stdin);
//	freopen("ddl.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=505;
int dp[12][N][N][3];
int v[N];
int s[N][N];
char c[N];
inline void ck(int &x,int p) {
	x=max(x,p);
}
int main() {
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		v[i]=read();
	} 
	for(int i=1;i<=n;i++) s[0][i]=1;
	for(int i=1;i<=n;i++) {
		scanf("%s",c+1);
		for(int j=1;j<=n;j++) {
			s[i][j]=c[j]-'0';
		}
	}
	memset(dp,-0x3f,sizeof dp);
	dp[0][0][0][0]=0;	int ans=0;
	int B=10;
	for(int i=0;i<=n;i++) {
		for(int j=0;j<=i;j++) {
			
//			if(s[i][i+1])dp[(i+1)%B][j][2]|=dp[i%B][j][2];
//			if(s[i][])
			for(int k=0;k<=i;k++) {
				//2:
//				dp[(i+1)%B][j]
				if(s[i][i+1]==1) ck(dp[(i+1)%B][j][k][2],dp[i%B][j][k][2]+v[i+1]);
				if(s[i][k]==1) ck(dp[i%B][k][j][1],dp[i%B][j][k][2]+v[k]);/*trans self*/
				
				if(s[j][i+2]==1) ck(dp[(i+2)%B][i+1][k][2],dp[i%B][j][k][1]+v[i+2]);
				if(s[j][k]==1) ck(dp[i%B][0][k][0],dp[i%B][j][k][1]+v[k]);/*trans self*/
			}
			if(s[j][i+1]==1) ck(dp[(i+1)%B][0][i+1][0],dp[i%B][0][j][0]+v[i+1]);
			if(s[j][i+3]==1) ck(dp[(i+3)%B][i+2][i+1][2],dp[i%B][0][j][0]+v[i+3]);
		}
		for(int j=0;j<=i;j++) {
			for(int k=0;k<=i;k++) {
				ans=max(ans,dp[i%B][j][k][0]);
				ans=max(ans,dp[i%B][j][k][1]);
				ans=max(ans,dp[i%B][j][k][2]);
				dp[i%B][j][k][0]=dp[i%B][j][k][1]=dp[i%B][j][k][2]=-1e9;
			}
		}
		
	}
//	for(int i=1;i<=n;i++) {
//		for(int j=0;j<=n;j++) {
////			cout<<dp[i][j][0][0]<<endl;
//			for(int k=0;k<=n;k++) {
//				for(int cnt=0;cnt<=2;cnt++) {
////					cout<<dp[i][j][k][cnt]<<" ";
//					ans=max(ans,dp[i][j][k][cnt]);
//				}
//				
//			}
//		}
//	}
	cout<<ans<<endl;
	return 0;
}

