#include <iostream>
#include <cstdio>
#include <queue>
#include <vector>
#include <cstring>
#define int long long
using namespace std;
const int N=1100,M=6e6+100;
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
int dis[M];
struct node{
	int v,w;
	bool operator < (node a) const{
		return w>a.w;
	}
};
int a[N][N];
priority_queue<node>q;
bool vis[M];
int n;
int cnt=1,fir[M],nxt[M],to[M],val[M];
inline void Add(int u, int v,int w) {
	to[++cnt] = v;
	val[cnt] = w;
	nxt[cnt] = fir[u];
	fir[u] = cnt;
}
void dij(int st){
	memset(dis,0x3f,sizeof dis);
	dis[st]=0;
	q.push(node{st,0});
	while(!q.empty()){
		node x=q.top();q.pop();
		int u=x.v;
		if(vis[u]) continue;
		vis[u]=1;
		if(u==a[n][n]) return ;
		for(int i=fir[u];i;i=nxt[i]){
			int v=to[i],w=val[i];
			if(dis[v]>dis[u]+w) {
				dis[v]=dis[u]+w;
				q.push(node{v,dis[v]});
			}
		}
	}
}
void add(int u,int v,int w){
	Add(u,v,w);
	Add(v,u,w);
}
void fil() {
	freopen("triangle.in","r",stdin);
	freopen("triangle.out","w",stdout);
}
signed main(){
	fil();
	n=read();
	int ans=0,tot=0;	
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=i;j++) {
			a[i][j]=++tot;
		}
	}
	for(int i=1;i<n;i++) {
		for(int j=1;j<=i;j++) {
			int x=read();
			add(a[i][j],a[i+1][j],x);
			ans+=x;
		}
	}
	for(int i=1;i<n;i++) {
		for(int j=1;j<=i;j++) {
			int x=read();
			add(a[i][j],a[i+1][j+1],x);
			ans+=x;
		}
	}
	for(int i=1;i<n;i++) {
		for(int j=1;j<=i;j++) {
			int x=read();
			add(a[i+1][j],a[i+1][j+1],x);
			ans+=x;
		}
	}	
	dij(1);
	cout<<ans-dis[a[n][n]];
	return 0;
}

