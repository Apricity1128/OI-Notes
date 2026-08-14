#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
//#define int long long
using namespace std;
inline int read(){
	int x=0; char ch=getchar();
	while(ch<'0'||ch>'9') ch=getchar();
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x;
}
const int N=1e2+10;
int a[N][N];
int h[N][N];
int vis[N][N];
int t;
int n,m;
int H;
struct node{
	int x,y;
}; 
int dx[4]={0,1,-1,0};
int dy[4]={1,0,0,-1}; 
queue<node > q;
int bfs(int x,int y){
	while(!q.empty()) q.pop();
	int chk=0;
	q.push({x,y});
	int sum=0;
	sum++;
	while(!q.empty()){
		node u=q.front();
		q.pop();
		for(int i=0;i<4;i++){
			int xx=u.x+dx[i],yy=u.y+dy[i];
			if(xx>=1&&xx<=n&&yy>=1&&yy<=m&&!a[xx][yy]){
				if(xx==1||xx==n||yy==1||yy==m) chk=1;
				sum++;
				a[xx][yy]=1;
				q.push({xx,yy});
			}
		}
	}
	if(!chk) return sum;
	else return 0;
}
int work(){
	int sum=0;
	for(int i=2;i<n;i++) for(int j=2;j<m;j++) if(!a[i][j]) a[i][j]=1,sum+=bfs(i,j);
	return sum;
}
void solve(){
	n=read(); m=read();
	H=0;
	int ans=0;
	for(int i=1;i<=n;i++) for(int j=1;j<=m;j++) h[i][j]=read(),H=max(H,h[i][j]);
	for(int w=1;w<=H;w++){
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				if(h[i][j]>=w) a[i][j]=1;
				else a[i][j]=0;
			}
		}
		ans+=work();
	}
	cout<<ans<<'\n';
}
void file(){
	freopen("water.in","r",stdin);
	freopen("water.out","w",stdout);
}
signed main(){
	file();
	t=read();
	while(t--){
		solve();
	}
	return 0;
}
