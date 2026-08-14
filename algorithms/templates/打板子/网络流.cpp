#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=550,M=5e3+100;
struct edge{
	int nxt,to,w;
}e[M*2];
int cnt=1;const int INF =1e9;

int head[N];
void add(int u,int v,int w){
	++cnt;
	e[cnt].w=w,e[cnt].to=v;
	e[cnt].nxt=head[u],head[u]=cnt;
}
int n,m,s,t,dep[N],now[N];
int bfs() {
	for(int i=1;i<=n;i++) dep[i]=INF;
	queue<int>q;
	q.push(s);
	now[s]=head[s];
	dep[s]=0;
	while(!q.empty()){
		int u=q.front();q.pop();
		if(u==t) return 1;
		for(int i=head[u];i;i=e[i].nxt){
			int v=e[i].to,w=e[i].w;
			if(dep[v]==INF&&w) {
				q.push(v);
				now[v]=head[v];
				dep[v]=dep[u]+1;
			}
		}
	}
	return 0;
}
int dfs(int u,int sum){
	if(u==t) return sum;
	int res=0;
	for(int i=now[u];i&&sum;i=e[i].nxt){
		now[u]=i;
		int v=e[i].to,w=e[i].w;
		if(dep[v]==dep[u]+1&&w){
			int flow=dfs(v,min(w,sum));
			if(flow==0) dep[v]=INF;
			sum-=flow;
			res+=flow;
			e[i].w-=flow;
			e[i^1].w+=flow;
		}
	}
	return res;
} 
signed main(){
	n=read(),m=read(),s=read(),t=read();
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

