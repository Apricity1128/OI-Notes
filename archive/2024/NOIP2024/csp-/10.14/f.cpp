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
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=2e6+5,mod=998244353;
int dp[N],ans=1,dep[N],m,n;
vector<int>s[N];
void dfs(int x,int fa,int t) {
	int cnt=0;
	dep[x]=dep[fa]+1;
	if(dep[x]==1) ans=ans*m%mod;
	if(dep[x]==2) ans=ans*(m-1-t)%mod;
	if(dep[x]>=3) {
		ans=ans*(m-2-t)%mod;
	}
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x,cnt);cnt++;
	}
}
signed main(){
	fil();
	n=read(),m=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs(1,0,0);
	cout<<ans<<endl;
	return 0;
}

