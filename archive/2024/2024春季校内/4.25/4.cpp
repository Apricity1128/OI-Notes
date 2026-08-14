#include <iostream>
#include <set>
#define ll long long
#define pii pair<char,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1e3+10;
#include <bitset>
bitset<1030>vis[N]; 
//bool vis[N][N];
int w[N][N];
short t[N][N];
int dx[8]={0,1,0,-1,1,-1,1,-1};
int dy[8]={1,0,-1,0,1,-1,-1,1};
int n,m; 
void dfs(int x,int y) {
	vis[x][y]=1;
	int tagsf=1,tagsg=1;
	for(int i=0;i<8;i++) {
		int nx=x+dx[i],ny=y+dy[i];
		if(nx<=0||nx>n||ny<=0||ny>m) continue;
		if(vis[nx][ny]==0&&w[nx][ny]==w[x][y]&&i<8) {
			dfs(nx,ny);
		}
		if(w[nx][ny]>w[x][y]) {
			tagsf=0;
		}else if(w[nx][ny]<w[x][y]){
			tagsg=0;
		}
	}
	if(tagsf) t[x][y]=1;
	if(tagsg) t[x][y]=2;
	if(tagsf&&tagsg) t[x][y]=3;
}
int T;
void check(int x,int y,int tag) {
	vis[x][y]=1;
	if(tag==t[x][y]||t[x][y]==3) {
	}else{
		T=0;
	}
	for(int i=0;i<8;i++) {
		int nx=x+dx[i],ny=y+dy[i];
		if(nx<=0||nx>n||ny<=0||ny>m) continue;
		if(!vis[nx][ny]&&w[nx][ny]==w[x][y]) {
			check(nx,ny,tag);
		}
	}
}
#include <cstring>
int main(){
	//fil();
	n=read();m=n;
//	set<int>st;
	int las=-1;
	int tt=1;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			w[i][j]=read();
			if(las==-1) {
				las=w[i][j];
			}else{
				if(w[i][j]!=las) tt=0;
			}
			las=w[i][j];
		}
	}
	if(tt==1) {
		cout<<1<<" "<<1<<endl;
		return 0;
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(!vis[i][j]) dfs(i,j);
		}
	}
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) vis[i][j]=0;
	int cnt1=0,cnt2=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(t[i][j]!=3&&t[i][j]!=0&&!vis[i][j]) {
				T=1,check(i,j,t[i][j]);
				if(T==1) {
					if(t[i][j]==1) cnt1++;
					else if(t[i][j]==2) cnt2++;
				}
			} 
		}
	}
	cout<<cnt1<<" "<<cnt2<<endl; 
	return 0; 
}
