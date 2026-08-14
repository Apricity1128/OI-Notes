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
map<int,int>mp;
int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};
char a[12][12];
int vis[21][12];
int ans,n,k,m;
void dfs(int x,int y,int step) {
//	cout<<x<<" "<<y<<" "<<step<<"\n";
	if(vis[x][y]) return ;
	vis[x][y]=1;
	if(step==k) {
		ans++;return ;
	}
	for(int i=0;i<4;i++) {
		int nx=x+dx[i],ny=y+dy[i];
		if(nx>=1&&nx<=n&&ny>=1&&ny<=m&&a[nx][ny]=='.') dfs(nx,ny,step+1);
	}
	vis[x][y]=0;
}
signed main(){
	//fil();
	n=read(),m=read(),k=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) cin>>a[i][j];
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			memset(vis,0,sizeof vis);
			if(a[i][j]=='.') {
				dfs(i,j,0);
//				cout<<ans<<"\n";
			}
		}
	}
	cout<<ans<<"\n";
	return 0;
}


