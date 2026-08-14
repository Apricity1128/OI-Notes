#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,y=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')y=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*y;
}
const int N=200003;
int n,m,S,T;
int frt[8*N],nxt[10*N],to[10*N],cnt;
int dp[8*N];
void add(int u,int v,int w){
	cnt++;
	nxt[cnt]=frt[u+w*(n+1)];
	frt[u+w*(n+1)]=cnt;
	to[cnt]=((w+1)%7)*(n+1)+v;
	return;
}
#define pint pair<int,int>
priority_queue< pint ,vector< pint >,greater< pint > >q;
bool vis[7*N];
signed main(){
	freopen("day.in","r",stdin);
	freopen("day.out","w",stdout);
	n=read(),m=read(),S=read(),T=read();
	for(int i=1;i<=n;i++)
		for(int j=0;j<7;j++){
			dp[i+j*(n+1)]=2000000000;
			add(i,i,j);
		}
	for(int i=1;i<=m;i++){
		int u=read(),v=read(),w=read();
		add(u,v,w-1);
		add(v,u,w-1);
	}
	dp[S]=0;
	q.push(make_pair(0,S));
	while(!q.empty()){
		int u=q.top().second;
		q.pop();
		if(vis[u])continue;
		vis[u]=1;
		for(int i=frt[u];i;i=nxt[i]){
			int v=to[i];
			if(dp[u]+1<dp[v]){
				dp[v]=dp[u]+1;
				q.push(make_pair(dp[v],v));
			}
		}	
	}
	int ans=2000000000;
	for(int i=0;i<7;i++)ans=min(ans,dp[T+i*(n+1)]);
	if(ans==2000000000){
		puts("-1");
		return 0;
	}
	printf("%d\n",ans);
	return 0;
}
