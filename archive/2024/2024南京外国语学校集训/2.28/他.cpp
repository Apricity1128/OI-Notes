#include <bits/stdc++.h>
#define ll long long
#define db double
#define il inline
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
int n,m,l; 
#define pii pair<db,db> 
#define fi first
#define se second
pii operator + (pii a,pii b) {
	return {a.fi+b.fi,a.se+b.se};
}
pii operator * (db a,pii b) {
	return {a*b.fi,a*b.se};
}
const int N=105;
pii dp[N][N*N*5];
db sumx[N];
struct node{
	int v;
	db w,x;
};
vector<node>s[N];
int ru[N];
int top[N];
int mp[N][N];
int main(){
	//fil();
	n=read(),m=read(),l=read();
	memset(mp,0x3f,sizeof mp);
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read(),x=read();
		s[u].push_back(node{v,w,x});
		mp[u][v]=min(mp[u][v],w);
		ru[v]++;
	}
	queue<int>q;
	for(int i=1;i<=n;i++) {
		if(ru[i]==0) cout<<i<<endl;
	}
	q.push(1);
	int cnt=0;
	while(!q.empty()) {
		int x=q.front();q.pop();
		top[++cnt]=x;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,k=s[x][i].x;
			sumx[x]+=k;
			ru[y]--;
			if(ru[y]==0) q.push(y);
		}
	} 
	int ed=top[cnt];
	for(int i=cnt;i>=1;i--) {
		int x=top[i];
		for(int j=0;j<=min(l,N*N*5-100);j++) {
			for(int k=0;k<s[x].size();k++) {
				int y=s[x][k].v;
				db w=s[x][k].w,t=s[x][k].x;
				if(j+w>l&&j+mp[x][y]>l) dp[x][j]=dp[x][j]+((t/sumx[x])*pii{0,1});
				else if(j+w>l&&j+mp[x][y]<=l) dp[x][j]=dp[x][j]+((t/sumx[x])*pii{w,1});
				else dp[x][j]=dp[x][j]+((t/sumx[x])*(dp[y][j+(int)w]+pii{w,0}));
			}
		}
	}
	printf("%.9lf",dp[1][0].fi/(1.0000-dp[1][0].se));
	return 0;
}
