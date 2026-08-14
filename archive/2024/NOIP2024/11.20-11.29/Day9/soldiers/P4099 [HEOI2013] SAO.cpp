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
void dfs(int x,int fa) {
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].fi;
		if(y==fa) continue;
		dfs(y,x);
	}
	int up=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].fi,c=s[x][i].se;
		if(y==fa) continue;
		for(int j=1;j<=up[y];j++) {
			int nup=up+j;
			f[x][i+j]+=(dp[x][i]*dp[y][op^1][j]%mod)
		}
		if(c==0) {
			f[x][i]+=(dp[x][])
		}else {
			
		}
	}
}
void work() {
	int n=read();
	for(int i=1;i<n;i++) {
		int x=read()+1;
		char c;cin>>c;
		if(c=='<') tmp=0;
		else tmp=1;
		int y=read()+1;
		s[x].push_back(pii(y,tmp));
		s[y].push_back(pii(x,tmp^1));
	}
	dfs(1,0);
	
}
signed main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}
