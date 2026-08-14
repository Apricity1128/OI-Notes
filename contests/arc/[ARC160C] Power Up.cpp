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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=2e5+500,mod=998244353;
int a[N],cnt[N];
vector<int>dp[N];
signed main(){
//	fil();
	int n=read();
	int m=2e5+50;
	for(int i=1;i<=n;i++) a[i]=read(),cnt[a[i]]++;
	int pre=0;
	dp[0].push_back(1);
	for(int i=1;i<=m;i++) {
		dp[i].resize((dp[i-1].size()+cnt[i])/2+10);
		for(int j=0;j<dp[i-1].size();j++) {
			(dp[i][(j+cnt[i])/2]+=dp[i-1][j])%=mod;
		}
		for(int j=dp[i].size()-2;j>=0;j--) (dp[i][j]+=dp[i][j+1])%=mod;
	}
	cout<<dp[m][0]<<endl;
	return 0;
}

