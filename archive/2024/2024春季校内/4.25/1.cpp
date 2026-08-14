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
//	freopen("data.out","w",stdout);
}
const int N=1e4+50,M=2e5+50;
struct edge{
	int to,w,nxt;
}e[M*2];
int tot=1;
int head[N];
void add(int u,int v,int w) {
	e[++tot].nxt=head[u],e[tot].to=v,e[tot].w=w;
	head[u]=tot;
}
void ad(int u,int v,int w) {
	add(u,v,w);add(v,u,0);
}
const int inf=1e9+7;
int st,ed;
int n,m;
int dep[N],vis[N],now[N];
bool bfs() {
	for(int i=1;i<=n*2+100;i++) dep[i]=inf,vis[i]=0; 
	queue<int>q;
	q.push(st);
	dep[st]=0;vis[st]=1;
	now[st]=head[st];
	while(!q.empty()) {
		int x=q.front();q.pop();
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to,w=e[i].w;
			if(!vis[y]&&w) {
				now[y]=head[y];
				dep[y]=dep[x]+1;
				q.push(y);vis[y]=1;
			} 
		}
	}
	return dep[ed]<inf-10;
} 
int dfs(int x,int sum) {
	int res=0;
	if(x==ed) return sum; 
	for(int i=now[x];i&&sum;i=e[i].nxt) {
		now[x]=i;
		int y=e[i].to,w=e[i].w;
		if(dep[y]==dep[x]+1&&w) {
			int flow=dfs(y,min(sum,w));
			sum-=flow,res+=flow;
			e[i].w-=flow,e[i^1].w+=flow;
		}
	}
	return res;
}
int dinic() {
	int ans=0;
	while(bfs()) {
		ans+=dfs(st,inf);
	}	
	return ans;
}
void work() {
	n=read();
	memset(head,0,sizeof head);tot=1;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			int x=read();
			if(x==1) ad(i,j+n,1);//s[i].push_back(j+n);
		}
	}
	st=n*2+1,ed=n*2+2;
	for(int i=1;i<=n;i++) {
		ad(st,i,1);ad(i+n,ed,1);
	}
	int x=dinic();
	if(x==n) puts("Yes");
	else puts("No");
}
int main(){
//	fil();
	int T=read();while(T--) work();
	return 0;
}
