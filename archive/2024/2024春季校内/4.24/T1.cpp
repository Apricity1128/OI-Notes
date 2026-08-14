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
const int N=1e5+50,M=2e6+50;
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
	for(int i=1;i<=n*m*5+100;i++) dep[i]=inf,vis[i]=0; 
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
int id(int x,int y) {
	return (x-1)*m+y; /**/
}
int v[200][200];
int main(){
//	fil();
	n=read(),m=read();
	st=n*m+1,ed=n*m+2; 
	int res=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			int x=read();res+=x;
			ad(st,id(i,j),x);
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			int x=read();res+=x;
			ad(id(i,j),ed,x);
		}	
	}
	int node=ed;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			int x=read();res+=x;
			ad(++node,id(i,j),inf);
			if(i+1<=n) ad(node,id(i+1,j),inf);
			if(i-1>=1) ad(node,id(i-1,j),inf);
			if(j+1<=m) ad(node,id(i,j+1),inf);
			if(j-1>=1) ad(node,id(i,j-1),inf);
			ad(st,node,x);
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			int x=read();res+=x;
			ad(id(i,j),++node,inf);
			if(i+1<=n) ad(id(i+1,j),node,inf);
			if(i-1>=1) ad(id(i-1,j),node,inf);
			if(j+1<=m) ad(id(i,j+1),node,inf);
			if(j-1>=1) ad(id(i,j-1),node,inf);
			ad(node,ed,x);
		}
	}

//	cout<<dinic()<<endl;	
	cout<<res-dinic();
	return 0;
}
