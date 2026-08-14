#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=1e5+500;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("partition.in","r",stdin);
	freopen("partition.out","w",stdout);
}
const int N=105,M=19;
int dp[N][M];
int main() {
//	fil();
	n=read(),K=read(),x=read();
	int m=(1<<K)-1;
	for(int i=1;i<=n;i++) {
		for(int j=0;j<=m;j++) {
			for(int k=0;k<=m;k++) {
				dp[i][k^j]=max(dp[i][j],dp[i-1][k]);
				if(k!=x) dp[i][j]=max(dp[i][j],dp[i-1][k]+1);
			}
		}
	}	
	return 0;
}

