#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("same.in","r",stdin);
	freopen("same.out","w",stdout);
}
const int N=555;
int dp[N][N];
vector<int>s[N];
char c[N];
void dfs(int x,int fa,int cntd,int cntq) {
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x,cntd+(c[x]=='D'),cntq+(c[x]=='?'));
	}
	for(int i=cntd;i<=cntd+cntq;i++) {
		int res1=0,res2=0;
		for(int y:s[x]) {
			if(y==fa) continue;
			res1+=dp[y][i];
			res2+=dp[y][i+1];
		}
		int u=x;
		if(c[x]=='?') {
			dp[u][i]=max(dp[u][i],max(res1+i,res2));
		} else if(c[x]=='N'){
			dp[u][i]=max(dp[u][i],res1+i);
		} else{
			dp[u][i]=max(dp[u][i],res2);
		}
	} 
}
signed main() {
	fil();
	int n=read(),q=read();
	scanf("%s",c+1);
	for(int i=1;i<n;i++) {
		int u=read();
		s[i+1].push_back(u);s[u].push_back(i+1);
	}
	while(q--) {
		int x=read();
		char op;scanf(" %c",&op);
		c[x]=op;
		memset(dp,0,sizeof dp);
		dfs(1,0,0+c[1]=='D',0+c[1]=='?');
		printf("%lld\n",dp[1][0]);
	}
	return 0;
}

