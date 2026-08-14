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
	freopen("data.out","w",stdout);
}
int tot=1;
int n,m;
const int N=5e5+5;
int vis[N],deg[N];
struct edge{
	int to,nxt;
}e[N*2];
int head[N];
void add(int u,int v) {
	e[++tot].to=v,e[tot].nxt=head[u];head[u]=tot;
}
void dfs(int x) {
	for(int &i=head[x];i;i=e[i].nxt) {
		if(!vis[i/2]) vis[i/2]=1+(x<=m),dfs(e[i].to); 
	}
}
int main(){
//	fil();
	n=read(),m=2e5+1;
	for(int i=1;i<=n;i++) {
		int u=read(),v=read();
		add(u,v+m),add(v+m,u);
		deg[u]++,deg[v+m]++;
	}
	for(int i=1;i<=2*m;i++) {
		if(deg[i]%2==1) add(0,i),add(i,0);
	}
	for(int i=1;i<=m;i++) dfs(i);
	for(int i=1;i<=n;i++) {
		putchar(vis[i]%2==0?'b':'r');
	}
	return 0;
}

