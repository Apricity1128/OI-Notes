#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,m;
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=300,M=2e4+100;
int head[N],now[N],dep[N],nxt[M];
int to[M],W[M],tott=1;
void add(int u,int v,int w){	
	to[++tott]=v,W[tott]=w;
	nxt[tott]=head[u],head[u]=tott;
	return ;
}
const int INF=0x3f3f3f3f;
int s,t;
int bfs() {
	queue<int>q;
	for(int i=1;i<=n;i++) dep[i]=INF;
	q.push(s);
	dep[s]=0;
	now[s]=head[s];
	while(!q.empty()) {
		int x=q.front();q.pop();
		if(x==t) return 1;
		for(int i=head[x];i;i=nxt[i]) {
			int y=to[i],w=W[i];
			if(dep[y]==INF&&w) {
				dep[y]=dep[x]+1;
				now[y]=head[y];
				q.push(y);
			}
		}
	}
	return 0;
}
int dfs(int x,int sum){
	int res=0;
	if(x==t||!sum) return sum; //
	for(int i=now[x];i;i=nxt[i]) {
		now[x]=i;
		int y=to[i],w=W[i];
		if(dep[y]==dep[x]+1&&w) {
			int flow=dfs(y,min(sum,w));
			if(!flow) dep[y]=INF;
			sum-=flow;
			res+=flow;
			W[i]-=flow;
			W[i^1]+=flow;
		}
		
	}
	return res;
}
signed main(){
	n=read(),m=read();
	s=read(),t=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		add(u,v,w);
		add(v,u,0);
	}
	int ans=0;
	while(bfs()) ans+=dfs(s,INF);		
	cout<<ans;
	return 0;
}

