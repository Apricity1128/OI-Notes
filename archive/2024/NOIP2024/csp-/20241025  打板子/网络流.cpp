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
const int N=550,M=5e4+500;
struct edge{
	int to,nxt,w;
}e[M*2];
int head[N];
int tot=1;
void add(int u,int v,int w) {
	e[++tot].to=v,e[tot].nxt=head[u],e[tot].w=w;
	head[u]=tot;
}
const int inf=1e9+7;
int cur[N],st,ed,n,m,dep[N],now[N];
bool bfs() {
	queue<int>q;
	q.push(st);
	for(int i=1;i<=n;i++) dep[i]=inf;
	dep[st]=0;now[st]=head[st];
	while(!q.empty()) {
		int x=q.front();q.pop();
		now[x]=head[x];
		if(x==ed) return 1;
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to,w=e[i].w;
			if(dep[y]<inf-10||w==0) continue;
			dep[y]=dep[x]+1;q.push(y);
		}		
	}
	return 0;
}
int dfs(int x,int sum) {
//	cout<<x<<endl;
	if(sum==0||x==ed) return sum;
	int res=0;
	for(int i=now[x];i&&sum;i=e[i].nxt) {
		now[x]=i;
		int y=e[i].to,w=e[i].w;
		if(w==0||dep[y]!=dep[x]+1) continue;
		int t=dfs(y,min(sum,w));
		sum-=t;res+=t;
		e[i].w-=t;e[i^1].w+=t;
	}
	return res;
}
int dinic() {
	int ans=0;
	while(bfs()) ans+=dfs(st,inf);
	return ans;
}
signed main(){
//	fil();
	n=read(),m=read(),st=read(),ed=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		add(u,v,w);add(v,u,0);
	}
	cout<<dinic()<<endl;;
	return 0;
}

