#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#include<queue>
#define N 105
#define MOD 998244353
#define inf 0x3f3f3f3f
#define pii pair<int,int>
#define mp make_pair
using namespace std;
template<typename T>
inline void read(T &x){
	int f=1;x=0;
	char cc=getchar();
	while(cc<'0'||cc>'9'){if(cc=='-')f=0;cc=getchar();}
	while(cc>='0'&&cc<='9'){x=(x<<3)+(x<<1)+(cc^48);cc=getchar();}
	if(!f)x=-x;
}
int dx[]={-1,0,1,0},dy[]={0,1,0,-1};
struct node{
	int x,y,h;
	bool operator <(node b){
		return h<b.h;
	}
}c[N*N];
int T,n,m,a[N][N],tot,ans;
bool vis[N][N],vis2[N][N];
queue<pii>Q;
int main(){
	freopen("water.in","r",stdin);
	freopen("water.out","w",stdout);
	read(T);
	while(T--){
		memset(vis,0,sizeof(vis));
		read(n),read(m);ans=tot=0;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				read(a[i][j]);
				c[++tot].x=i,c[tot].y=j,c[tot].h=a[i][j];
			}
		}
//		puts("");
		sort(c+1,c+1+tot);
		for(int i=1;i<=tot;i++){
			if(vis[c[i].x][c[i].y])continue;
//			printf("%d %d\n",c[i].x,c[i].y);
			memset(vis2,0,sizeof(vis2));
			int mn=inf,flag=1;
			Q.push(mp(c[i].x,c[i].y));vis2[c[i].x][c[i].y]=1;
			while(!Q.empty()){
				int x=Q.front().first,y=Q.front().second;
				Q.pop();
				if(x<1||x>n||y<1||y>m)flag=0;
				for(int k=0;k<4;k++){
					int xx=x+dx[k],yy=y+dy[k];
					if(a[xx][yy]>a[c[i].x][c[i].y])mn=min(mn,a[xx][yy]);
					else if(xx<1||xx>n||yy<1||yy>m){
						flag=0;break;
					}
					else if(!vis2[xx][yy])Q.push(mp(xx,yy)),vis2[xx][yy]=1;
				}
			}
			memset(vis2,0,sizeof(vis2));
			if(flag)Q.push(mp(c[i].x,c[i].y));vis2[c[i].x][c[i].y]=1;
			while(!Q.empty()){
				int x=Q.front().first,y=Q.front().second;
				Q.pop();
				ans+=mn-a[x][y],a[x][y]=mn;
				for(int k=0;k<4;k++){
					int xx=x+dx[k],yy=y+dy[k];
					if(a[xx][yy]>=a[c[i].x][c[i].y])continue;
					if(xx<1||xx>n||yy<1||yy>m||vis2[xx][yy])continue;
					Q.push(mp(xx,yy)),vis2[xx][yy]=1,vis[xx][yy]=1;
				}
			}
//			for(int i=1;i<=n;i++){
//				for(int j=1;j<=m;j++)printf("%d ",a[i][j]);
//				puts("");
//			}
//			printf("%d\n",ans);
		}
		printf("%d\n",ans);
	}
	return 0;
}

