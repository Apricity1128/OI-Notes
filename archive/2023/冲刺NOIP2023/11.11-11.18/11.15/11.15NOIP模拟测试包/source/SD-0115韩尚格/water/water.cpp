#include<iostream>
#include<queue>
#include<cstring> 
using namespace std;
const int N=1e2+5;
int t,n,m,ans,f[N][N],vis[N][N],flo[N][N];
int d[4][2]={{0,1},{0,-1},{1,0},{-1,0}};
queue<pair<int,int> >q;
int chk(int x,int y){
	if(x<=0||y<=0) return 0;
	if(x>n||y>m) return 0;
}
void solve(int x,int y){
	q.push(make_pair(x,y));
	int vp=1e9;
	while(!q.empty()){
		int x=q.front().first,y=q.front().second;
		q.pop();
		flo[x][y]=1;
		for(int i=0;i<4;i++){
			int dx=x+d[i][0],dy=y+d[i][1];
			if((!flo[dx][dy])&&(!vis[dx][dy])&&chk(dx,dy)) q.push(make_pair(dx,dy));
			if(vis[dx][dy]&&chk(dx,dy)){
				vp=min(vp,f[dx][dy]);
			}
		}
	}
	q.push(make_pair(x,y));
	while(!q.empty()){
		int x=q.front().first,y=q.front().second;
		q.pop();
		flo[x][y]=2;
		if(f[x][y]<vp) ans+=(vp-f[x][y]);
		for(int i=0;i<4;i++){
			int dx=x+d[i][0],dy=y+d[i][1];
			if((flo[dx][dy]==1)&&(!vis[dx][dy])&&chk(dx,dy)) q.push(make_pair(dx,dy));
		}
	}
}
int main(){
	freopen("water.in","r",stdin);
	freopen("water.out","w",stdout);
	cin>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				cin>>f[i][j];
			}
		}
		for(int i=1;i<=n;i++){
			q.push(make_pair(i,1));
			q.push(make_pair(i,m));
		}
		for(int i=2;i<m;i++){
			q.push(make_pair(1,i));
			q.push(make_pair(n,i));
		}
		while(!q.empty()){
			int x=q.front().first,y=q.front().second;
			q.pop();
			vis[x][y]=1;
			for(int i=0;i<4;i++){
				int dx=x+d[i][0],dy=y+d[i][1];
				if((!vis[dx][dy])&&f[dx][dy]>=f[x][y]) q.push(make_pair(dx,dy));
			}
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				if((!vis[i][j])&&(!flo[i][j])){
					solve(i,j);
					continue;
				}
			}
		}
		cout<<ans<<"\n";
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				vis[i][j]=flo[i][j]=0;
			}
		}
		ans=0;
	}
	return 0;
}
