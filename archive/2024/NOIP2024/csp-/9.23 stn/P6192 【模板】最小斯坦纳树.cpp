#include <bits/stdc++.h>
#define ll long long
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
int n,m,k; const int N=105,M=(1<<10)+5;
vector<pii>g[N];int vis[N],p[N],dp[N][M];
queue<int>q;
void spfa(int s) {
	while(!q.empty()) {
		int x=q.front();q.pop();
		vis[x]=0;
		for(int i=0;i<g[x].size();i++) {
			int y=g[x][i].fi,w=g[x][i].se;
			if(dp[y][s]>dp[x][s]+w) {
				dp[y][s]=dp[x][s]+w;
				if(!vis[y]) q.push(y),vis[y]=1;
			} 
		}
	}
}
int main(){
	n=read(),m=read(),k=read();
	memset(dp,0x3f,sizeof dp);
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		g[u].push_back(pii(v,w));g[v].push_back(pii(u,w));
	}
	
	for(int i=1;i<=k;i++) {
		p[i]=read();dp[p[i]][1<<i-1]=0;
	}
	int S=(1<<k);
	for(int s=0;s<S;s++) {
		for(int i=1;i<=n;i++) {
			for(int t=(s-1)&s;t;t=(t-1)&s) {
				dp[i][s]=min(dp[i][s],dp[i][t]+dp[i][s^t]);
			}
			q.push(i),vis[i]=1;
		}
		spfa(s);
	}
	cout<<dp[p[2]][S-1];
	return 0;
}

