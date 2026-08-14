#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}

void fil() {
	freopen("history-sample1.in","r",stdin);
	freopen("kitty.out","w",stdout);
}
const int N=1e5+15,D=205; 
int f[N][D],g[N][D],t[N][D];
int d;
struct edge{
	int to,nxt;
}e[N*2];
int head[N];
int cnt=1;
void add(int u,int v){
	e[++cnt].to=v,e[cnt].nxt=head[u];
	head[u]=cnt;
}
void dfs1(int x,int fa){
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].to;
		if(y==fa) continue;
		dfs1(y,x);
		for(int j=200;j>=1;j--) f[x][j]+=f[y][j+1];
	}
}
int sum[N][D];
void dfs2(int x,int fa){
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].to;
		if(y==fa) continue;
		for(int d=200;d>=0;d--) sum[x][d+1]+=f[y][d+1];
	}
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].to;
		if(y==fa) continue;
		for(int d=200;d>=1;d--) g[y][d-1]=t[x][d]+g[x][d]+sum[x][d+1]-f[y][d+1];
		dfs2(y,x);
	}
}
int main(){
//	fil();
	int n=read(),m=read(),T=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		add(u,v);add(v,u);
	}
	for(int i=1;i<=m;i++) {
		int x=read(),a=read();
		f[x][a]++;t[x][a]++;
	}
	dfs1(1,0),dfs2(1,0);
	for(int i=1;i<=n;i++) {
		int sum=0;
		for(int j=0;j<=200;j++) sum+=(f[i][j]+g[i][j])*j;
		printf("%d ",sum);
	}
	return 0;
}

