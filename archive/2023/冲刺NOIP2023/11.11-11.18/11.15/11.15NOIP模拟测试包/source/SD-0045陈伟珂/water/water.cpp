#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;


const int N=3100;
int t;
int n,m;
int a[N][N];
int f[N][N];
int hest[N][N];
int vis[N][N]; 
int tt;
int movx[4]={0,0,-1,1},movy[4]={1,-1,0,0};
int ans=0;

//O(n*m*h_i)?

void flow(int x,int y,int p){
	if(vis[x][y])
		return ;
	++tt;
	//cerr<<"QWQ"<<x<<" "<<y<<" "<<tt<<" "<<p<<endl;
	vis[x][y]=1;
	hest[x][y]=p;
	for(int i=0;i<4;++i){
		for(int j=0;j<4;++j){
			int nx=movx[i]+x,ny=movy[i]+y;
			if(nx==0 || ny==0 || nx>n || ny>m){
				hest[x][y]=a[x][y];
				return ;
			}
			if(a[nx][ny]>a[x][y])
				continue;
		//hest[nx][ny]=a[x][y];
			flow(nx,ny,p);
			hest[x][y]=min(hest[x][y],hest[nx][ny]);
		}
	}/*
	for(int i=0;i<4;++i){
		int nx=movx[i]+x,ny=movy[i]+y;
	//	if(hest[nx][ny]==0)
	//		continue;
		if(a[nx][ny]>a[x][y])
			hest[x][y]=min(hest[x][y],a[nx][ny]);
		else
			hest[x][y]=min(hest[x][y],hest[nx][ny]);
	}*/
	if(hest[x][y]<a[x][y])
		hest[x][y]=a[x][y];
}

int main(){
	freopen("water.in","r",stdin);
	freopen("water.out","w",stdout);
	cin>>t;
	while(t--){
		memset(vis,0,sizeof(vis));
		memset(hest,0,sizeof(hest)); 
		ans=0;
		cin>>n>>m;
		tt=0;
		for(int i=1;i<=n;++i){
			for(int j=1;j<=m;++j){
				cin>>a[i][j];
			}
		}
		for(int i=1;i<=n;++i){
			for(int j=1;j<=m;++j){
				int px=0,py=0;
				for(int x=1;x<=n;++x){
					for(int y=1;y<=m;++y){
						if(vis[x][y])
							continue;
						if(a[px][py]<a[x][y]){
							px=x,py=y;
						}
					}
				}
				if(px==0 && py==0)
					break;
				if(tt==n*m)
					break;
				flow(px,py,a[px][py]);
			}
			if(tt==n*m)
				break;
		}
		for(int i=1;i<=n;++i){
			for(int j=1;j<=m;++j){
				if(a[i][j]>=hest[i][j])
					continue;
				ans+=hest[i][j]-a[i][j];
			}
		}
		cerr<<"--------------"<<endl;
		for(int i=1;i<=n;++i){
			for(int j=1;j<=m;++j)
				cerr<<hest[i][j]<<" ";
			cerr<<"\n";
		}
		cout<<ans<<"\n";
	}
	return 0;
}
