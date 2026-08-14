#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
} 
void fil() {
	freopen("box3.in","r",stdin);
	freopen("box.out","w",stdout);
} 
const int N=1605,M=3e6+5555;
char c[N][N];
int n,m,q;
int dx[4]={0,-1,0,1},dy[4]={-1,0,1,0};
int low[M],dfn[M];
int cnt;
int scc[M],sccid;
vector<int>s[M];
int top;
int st[M];
void tarjan(int x,int fa) {
	low[x]=dfn[x]=++cnt;
	st[++top]=x;
	int son=0; 
	for(int y:s[x]) {
		if(!dfn[y]) {
			son++;
			tarjan(y,x); 
			low[x]=min(low[x],low[y]);
			if(low[y]>=dfn[x]) {
				sccid++;
				while(st[top+1]!=y) scc[st[top--]]=sccid;
				scc[x]=sccid;
			}
		}else{
			low[x]=min(low[x],dfn[y]);
		}
	}
	if(fa==0) {
		if(son==0){
			scc[x]=++sccid;
		}
	}
}
int id(int x,int y) {
	return (x-1)*m+y;
}
int dp[N][N][4];
int vis[M];
void pre_dfs(int x) {
	if(vis[x]) return ;
	vis[x]=1;
	for(int y:s[x]) {
		pre_dfs(y);
	}
}
void dfs(int x,int y,int t) {
	if(dp[x][y][t]) return ;
	if(x<1||y<1||x>n||y>m) {
		puts("WA");
		exit(0);
	}
	dp[x][y][t]=1;
	int px=x+dx[t],py=y+dy[t];
	for(int i=0;i<4;i++) {
		if(i!=t) {
			int nx=x+dx[i],ny=y+dy[i];
			if(nx<1||nx>n||ny<1||ny>m||c[nx][ny]!='.') continue;
			if(scc[id(x+dx[t],y+dy[t])]==scc[id(nx,ny)]) dfs(x,y,i);
		}
	}
	if(t==0&&y<m&&c[x][y+1]=='.') dfs(x,y+1,t);
	if(t==1&&x<n&&c[x+1][y]=='.') dfs(x+1,y,t);
	if(t==2&&y>1&&c[x][y-1]=='.') dfs(x,y-1,t);
	if(t==3&&x>1&&c[x-1][y]=='.') dfs(x-1,y,t);
	return ;
}
pii posa,posb;
int main() {
	fil();
	n=read(),m=read(),q=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",c[i]+1);
		for(int j=1;j<=m;j++) {
			if(c[i][j]=='A') {
				posa=pii(i,j);
				c[i][j]='.'; 
			}else if(c[i][j]=='B') {
				posb=pii(i,j);
				c[i][j]='#';
			}
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(c[i][j]=='.'&&c[i][j+1]=='.') {
				s[id(i,j)].push_back(id(i,j+1));
				s[id(i,j+1)].push_back(id(i,j));
			} 
			if(c[i][j]=='.'&&c[i+1][j]=='.') {
				s[id(i,j)].push_back(id(i+1,j));
				s[id(i+1,j)].push_back(id(i,j));
			}
		}
	}
	pre_dfs(id(posa.fi,posa.se));
	c[posb.fi][posb.se]='.';	
	for(int i=0;i<4;i++) {
		int x=posb.fi,y=posb.se;
		int nx=x+dx[i],ny=y+dy[i];
		if(c[nx][ny]=='.'&&(nx>=1&&nx<=n&&ny>=1&&ny<=m)) {
			s[id(nx,ny)].push_back(id(x,y));
			s[id(x,y)].push_back(id(nx,ny));
		}
	} 
	tarjan(id(posa.fi,posa.se),0);	
	for(int i=0;i<4;i++) {
		int x=posb.fi,y=posb.se;
		int nx=x+dx[i],ny=y+dy[i];
		if(nx<1||nx>n||ny<1||ny>m) continue;
		if(vis[id(nx,ny)]) {
			dfs(x,y,i);
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			cout<<dp[i][j][0]+dp[i][j][1]+dp[i][j][2]+dp[i][j][3]<<" ";
		}
		cout<<endl;
	}
	for(int i=1;i<=q;i++) {
		int x=read(),y=read();
		int res=0;
		for(int j=0;j<4;j++) {
			if(dp[x][y][j]) {
				res=1;
			}
		}
		if(res==0) puts("NO");
		else puts("YES");
	}
}
