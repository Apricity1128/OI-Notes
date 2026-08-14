#include <bits/stdc++.h>
#define ll long long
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
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
bool st;
const int N=3e6,M=5e5+100;
int cnt=1;
struct edge{
	int to,w,nxt;
}e[M*2];
int head[N];
void add(int u,int v,int w) {
	e[++cnt].to=v,e[cnt].w=w;
	e[cnt].nxt=head[u],head[u]=cnt;
	return ;
}
int s,t;
int dep[N],now[N];
#define inf (0x3f3f3f3f)
bool bfs(){
	queue<int>q;
	q.push(s);
	memset(dep,0x3f,sizeof dep); 
	dep[s]=0;
	while(!q.empty()) {
		int x=q.front();q.pop();
		now[x]=head[x];
		if(x==t) return 1;
		for(int i=head[x];i;i=e[i].nxt){
			int v=e[i].to,w=e[i].w;
			if(w&&dep[v]>=inf) {
				dep[v]=dep[x]+1;
				q.push(v);
				now[v]=head[v];
			} 
		}
	}
	return 0;
}
int dfs(int x,int sum) {
	int res=0;
	if(x==t||!sum) return sum;
	for(int i=now[x];i&&sum /**/ ;i=e[i].nxt){
		now[x]=i;
		int v=e[i].to,w=e[i].w;
		if(w&&dep[v]==dep[x]+1) {
			int flow=dfs(v,min(w,sum));
			if(flow==0) dep[v]=inf;
			sum-=flow;
			res+=flow;
			e[i].w-=flow;
			e[i^1].w+=flow;
		} 
	}
	return res;
}
bool ed;
signed main(){
	//fil();
	cout<<(double)fabs(&ed-&st)/1024/1024<<"MB\n"; 
	int n=read(),m=read();
	s=read(),t=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		add(u,v,w);
		add(v,u,0);
	}
	int ans=0;
	while(bfs()) ans+=dfs(s,inf);
	cout<<ans;
	return 0;
}

