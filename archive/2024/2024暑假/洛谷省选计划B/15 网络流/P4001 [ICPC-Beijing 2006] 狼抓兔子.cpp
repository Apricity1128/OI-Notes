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
const int N=2e6+5,M=6e6+5;
struct edge{
	int to,nxt,w;
}e[M];
int tot=1;
int head[N];
//vis[N],dep[N],now[N];
void add(int u,int v,int w) {
	e[++tot].nxt=head[u],e[tot].w=w,e[tot].to=v;
	head[u]=tot;
} 
void ad(int u,int v,int w) {
	add(u,v,w);add(v,u,w);
}
void addd(int u,int v,int w) {
	add(u,v,w);add(v,u,w);
}
int st,ed,n,m;
//const int inf=1e15+5;
//bool bfs() {
//	for(int i=1;i<=n*m+100;i++) dep[i]=inf,vis[i]=0; 
//	queue<int>q;
//	q.push(st);
//	dep[st]=0;vis[st]=1;
//	now[st]=head[st];
//	while(!q.empty()) {
//		int x=q.front();q.pop();
//		for(int i=head[x];i;i=e[i].nxt) {
//			int y=e[i].to,w=e[i].w;
//			if(!vis[y]&&w) {
//				now[y]=head[y];
//				dep[y]=dep[x]+1;
//				q.push(y);vis[y]=1;
//			} 
//		}
//	}
//	return dep[ed]<inf-10;
//} 
//int dfs(int x,int sum) {
//	int res=0;
//	if(x==ed) return sum; 
//	for(int i=now[x];i&&sum;i=e[i].nxt) {
//		now[x]=i;
//		int y=e[i].to,w=e[i].w;
//		if(dep[y]==dep[x]+1&&w) {
//			int flow=dfs(y,min(sum,w));
//			sum-=flow,res+=flow;
//			e[i].w-=flow,e[i^1].w+=flow;
//		}
//	}
//	return res;
//}
//int dinic() {
//	int ans=0;
//	while(bfs()) {
//		ans+=dfs(st,inf);
//	}	
//	return ans;
//}
int id(int x,int y) {
	return (x-1)*m+y;
}
struct node{
	int v,w;
	bool operator < (node b) const{
		return w>b.w;
	}
};
int dis[N],vis[N];
int dij() {
	priority_queue<node>q;
	memset(dis,0x3f,sizeof dis);
	dis[st]=0;
	q.push(node{st,0});
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to,w=e[i].w;
			if(dis[y]>dis[x]+w) {
				dis[y]=dis[x]+w;
				q.push(node{y,dis[y]});
			}
		}
	}
	return dis[ed];	
}
const int C=1e3+5;
int a[C][C],b[C][C],c[C][C];
signed main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m-1;j++) {
			a[i][j]=read(); 
		}
	}
	for(int i=1;i<n;i++) {
		for(int j=1;j<=m;j++) {
			b[i][j]=read();
		}
	}
	for(int i=1;i<n;i++) {
		for(int j=1;j<m;j++) {
			c[i][j]=read();
		}
	}
	int d=n*m;
	st=d+n*m+1,ed=d+n*m+2;
	for(int i=1;i<n;i++) {
		for(int j=1;j<m;j++) {
			ad(id(i,j),id(i,j)+d,c[i][j]);
			
			if(j<m-1) ad(id(i,j),id(i,j+1)+d,b[i][j+1]);
			else ad(id(i,j),ed,b[i][j+1]);
			
			
			if(i>1)ad(id(i,j),id(i-1,j)+d,a[i][j]);
			else ad(id(i,j),ed,a[i][j]);
			
			
			if(j==1) {
				ad(id(i,j)+d,st,b[i][j]);
			}
			if(i==n-1) {
				ad(id(i,j)+d,st,a[i+1][j]);
			}
		}
	}
	cout<<dij()<<endl;;
//	cout<<dinic()<<endl;
	return 0;
}

