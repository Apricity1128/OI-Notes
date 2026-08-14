#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("water.in","r",stdin);
	freopen("water.out","w",stdout);
}
int dx[4]={0,1,0,-1},dy[4]={1,0,-1,0};
const int N=105;
int tag[N][N],w[N][N],h[N][N];
int n,m;
void dfs(int x,int y,int f){
//	cout<<x<<" "<<y<<endl;
	tag[x][y]=1;
	for(int i=0;i<4;i++) {
		int nx=x+dx[i],ny=y+dy[i];
		if(nx<=0||nx>n) continue;
		if(ny<=0||ny>m) continue;
		if(h[nx][ny]>=f) continue;
		if(tag[nx][ny]) continue;
		dfs(nx,ny,f);
	}
}
void check(int x,int y) {
	if(tag[x][y]==0) return ;
	tag[x][y]=0;
	for(int i=0;i<4;i++) {
		int nx=x+dx[i],ny=y+dy[i];
		if(nx<=0||nx>n) continue;
		if(ny<=0||ny>m) continue;
		if(tag[nx][ny]==0) continue; 
		check(nx,ny);
	}
}
int main() {
//	fil();
	int t=read();
while(t--) {
	int maxh=0;
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++)
		w[i][j]=tag[i][j]=h[i][j]=0;
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			h[i][j]=read();
			maxh=max(maxh,h[i][j]);
		}
	}
	for(int f=0;f<=maxh;f++) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) {
				if(h[i][j]<f&&!tag[i][j]) dfs(i,j,f);
				
			}
		}
		for(int i=1;i<=n;i++) check(i,1),check(i,m);
		for(int i=1;i<=m;i++) check(1,i),check(n,i);
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) {
				if(tag[i][j]) w[i][j]=f;
				tag[i][j]=0;
			}
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(w[i][j]) {
				ans+=(w[i][j]-h[i][j]);
			}
		}
	}
	cout<<ans<<endl;
}
	return 0;
}

