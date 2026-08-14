#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
}
struct node{
	int v,w,typ;
};
const int N=500;
int dp[N][5500];
vector<node>s[N],d[N];
struct T{
	int v,k;
};
const int inf=1e18;
const int mod=998244353;
int n;
void bfs(int st) {
	queue<T>q;
	for(int i=1;i<=n;i++) {
		for(int j=0;j<=n;j++) {
			dp[i][j]=inf;
		}
	}
	dp[st][0]=0;
	q.push(T{st,0}); 
	while(!q.empty()) {
		int x=q.front().v,k=q.front().k;
		q.pop();
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w,typ=s[x][i].typ;
			if(k+typ>=n) continue;
			if(k+typ<0) continue; 
			if(dp[y][k+typ]>dp[x][k]+w) {
				dp[y][k+typ]=dp[x][k]+w;
				q.push(T{y,k+typ});	
			}
		} 	
	}
}
struct P{
	int u,v,id;
};
bool cmp(P a,P b){
	return a.u<b.u;
}
const int M=1e5+100;
int ans[M];P Q[M];
signed main(){
//	fil();
	n=read();
	int m=read(),q=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read(),typ=read();
		if(typ==2) typ=-1;
		s[u].push_back(node{v,w,typ});
		d[v].push_back(node{u,w,typ});
	}
	for(int i=1;i<=q;i++) {
		int u=read(),v=read();
		Q[i]=(P){u,v,i};
	}
	sort(Q+1,Q+1+q,cmp);
	bfs(1);
	for(int i=1;i<=q;i++) {
		if(Q[i].u!=Q[i-1].u) {
//			bfs(Q[i].u);
		}
		ans[Q[i].id]=dp[Q[i].v][0];
	}
	for(int i=1;i<=q;i++) {
		if(ans[i]>=inf-100) printf("-1\n");
		else printf("%lld\n",ans[i]%mod);
	}
	return 0;
}

