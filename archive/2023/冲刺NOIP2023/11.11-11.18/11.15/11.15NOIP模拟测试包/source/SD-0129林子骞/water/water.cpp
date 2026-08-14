#include<bits/stdc++.h>
using namespace std;
#define is ==
const int N=110;
int h[N][N],f[N][N];
int vis[N][N];
int n,m,ans;
int dx[4]={1,-1,0,0};
int dy[4]={0,0,1,-1};
struct node{int x,y;};
node mem[10100];int tot=0;
bool dfs(int x,int y){
	if(vis[x][y])return 1;
	//cout<<x<<" "<<y<<" ";
	vis[x][y]=1;mem[++tot]=(node){x,y};
	int ans=1;
	for(int i=0;i<4;i++){
		//cout<<ans<<" ";
		int x1=x+dx[i],y1=y+dy[i];
		if(x1<1||x1>n||y1<1||y1>m){ans=0;continue;}
		if(f[x1][y1]<f[x][y]){ans=0;continue;}
		if(f[x1][y1] is f[x][y]&&!dfs(x1,y1))ans=0;
	}
	//cout<<endl;
	//cout<<x<<" "<<y<<" "<<ans<<endl;
	return ans;
}
int main(){
	ios::sync_with_stdio(false);
	freopen("water.in","r",stdin);
	freopen("water.out","w",stdout);
	int t;cin>>t;
	while(t--){
		cin>>n>>m;
		int maxi=0;
		for(int i=1;i<=n;i++)
			for(int j=1;j<=m;j++)
				cin>>h[i][j],f[i][j]=h[i][j],maxi=max(maxi,h[i][j]);
		ans=0;
		for(int i=1;i<=maxi;i++){
			//cout<<i<<endl;
			memset(vis,0,sizeof(vis));
			for(int x=1;x<=n;x++)
				for(int y=1;y<=m;y++)
					if(f[x][y] is i&&!vis[x][y]){
						tot=0;
						if(dfs(x,y) is 1){
							//cout<<x<<" "<<y<<endl;
							for(int i=1;i<=tot;i++){f[mem[i].x][mem[i].y]++,ans++;//cout<<mem[i].x<<" "<<mem[i].y<<endl;
							}
						}
					}
		}
		cout<<ans<<endl;
//		for(int i=1;i<=n;i++){ 
//			for(int j=1;j<=m;j++)
//				cout<<f[i][j]<<" ";
//			cout<<endl; 
//			} 
	}
	return 0;
} 
