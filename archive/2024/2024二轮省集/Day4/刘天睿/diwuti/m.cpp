#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
//	freopen("diliuti.in","r",stdin);
//	freopen("diliuti.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=665;
int v[N],a[N],b[N],c[N],d[N],s[N][N],dp[20][(1<<18)][20];
priority_queue<int>q[N];
int main() {
	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		v[i]=read();
	}
	for(int i=1;i<=m;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
	for(int i=1;i<=m;i++) c[i]=read();
	for(int i=1;i<=m;i++) d[i]=read();
	for(int i=1;i<=m;i++) {
		for(int j=1;j<=m;j++) {
			s[i][j]=abs(v[a[i]]-v[c[i]])+b[i]+d[i];
//			q[i].push(s[i][j]);
		}
	}	
	memset(dp,0x3f,sizeof dp);
	dp[0][0][0]=0;
	for(int i=1;i<=m;i++) {
		for(int j=0;j<(1<<m);j++) {
			dp[i][0][0]=0;
			for(int t=1;t<=m;t++) {
				dp[i][j][t]=dp[i-1][j][t];
				for(int k=1;k<=m;k++) {
					dp[i][j|(1<<(k-1))][t]=dp[i-1][j][t];
					if(((1<<(k-1))&j)==0&&t>0) dp[i][j|(1<<(k-1))][t]=min(dp[i-1][j][t-1]+s[i][k],dp[i][j|(1<<(k-1))][t]); 
				}
			}
		}
	}
	cout<<dp[m][(1<<m)-1][m]<<endl;
	for(int i=1;i<=m;i++) {
		int ans=1e15;
		for(int j=0;j<(1<<m);j++) {
			if(__builtin_popcount(j)==i) ans=min(ans,dp[m][j][i]);
		}
		cout<<ans<<"\n";
	}
	return 0;	
}

