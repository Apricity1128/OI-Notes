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
	freopen("channel1.in","r",stdin);
//	freopen("data.out","w",stdout);
}
int n,m,p;
const int N=2e3+50,S=(1<<12)+10;
vector<pii>s[N];pii b[N];
int f[S][N],vis[N],res[S],col[S];
int dp[S];queue<int>q;
void spfa(int t) {
	while(!q.empty()) {
		int x=q.front();q.pop();
		vis[x]=0;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].fi,w=s[x][i].se;
			if(f[t][y]>f[t][x]+w) {
				f[t][y]=f[t][x]+w;
				if(!vis[y]) q.push(y),vis[y]=1;
			}
		}
	}
}
int main(){
	n=read(),m=read(),p=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(pii(v,w));s[v].push_back(pii(u,w));
	}
	memset(f,0x3f,sizeof f);memset(res,0x3f,sizeof res);
	memset(dp,0x3f,sizeof dp);
	for(int i=1;i<=p;i++) {
		int c=read(),d=read();
		b[i]=pii(c,d);f[1<<i-1][d]=0;
		col[c]|=(1<<i-1);
	}
	for(int i=1;i<(1<<p);i++) {
		for(int j=1;j<=n;j++) {
			for(int t=i&(i-1);t;t=(t-1)&i) {
				f[i][j]=min(f[i][j],f[t][j]+f[i^t][j]);
			}
			q.push(j);vis[j]=1;
		}
		spfa(i);
		for(int j=1;j<=n;j++) res[i]=min(res[i],f[i][j]);
	}
	dp[0]=0;
	for(int i=0;i<(1<<p);i++) {
		for(int t=i/**/;t;t=(t-1)&i) {
			int num=0;
			for(int j=1;j<=n;j++) if(t&(1<<j-1)) num|=col[b[j].fi];
			dp[i]=min(dp[i],dp[i^t]+res[num]);
		}
	}
	cout<<dp[(1<<p)-1];
	return 0;
}
