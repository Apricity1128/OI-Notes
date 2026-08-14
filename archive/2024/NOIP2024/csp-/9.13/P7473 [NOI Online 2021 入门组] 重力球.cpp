#include <bits/stdc++.h>
#define ll long long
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
const int N=255,M=8*N;
int mp[N][N];
int dx[4]={0,1,0,-1},dy[4]={1,0,-1,0};
pii id[M];
int trans[N][N],d[M],u[M],l[M],r[M],fl[M],fr[M],fu[M],fd[M];
int dp[M][M],vis[M][M],dis[M][M];
int cnt;
void bfs() {	queue<pii>q;

	for(int i=1;i<=cnt;i++) {
		dis[i][i]=0;q.push(pii(i,i));
//		for(int j=1;j<=cnt;j++) q.push(pii(i,j)); 
	}
//	q.push(pii(x,x));dis[x][x]=0;
	while(!q.empty()) {
		int x=q.front().fi,y=q.front().se;q.pop();
		cout<<x<<" "<<y<<" "<<fl[x]<<" "<<fr[y]<<endl; 
		if(dis[fl[x]][fl[y]]>dis[x][y]+1) dis[fl[x]][fl[y]]=dis[x][y]+1,q.push(pii(fl[x],fl[y]));
		if(dis[fr[x]][fr[y]]>dis[x][y]+1) dis[fr[x]][fr[y]]=dis[x][y]+1,q.push(pii(fr[x],fr[y]));
		if(dis[fu[x]][fu[y]]>dis[x][y]+1) dis[fu[x]][fu[y]]=dis[x][y]+1,q.push(pii(fu[x],fu[y]));
		if(dis[fd[x]][fd[y]]>dis[x][y]+1) dis[fd[x]][fd[y]]=dis[x][y]+1,q.push(pii(fd[x],fd[y]));
	}
}
int dfs(int x,int y) {
	return dis[x][y];
//	cout<<x<<" "<<y<<" d: "<<d[x]<<" "<<d[y]<<" l:"<<l[x]<<" "<<l[y]<<" r:"<<r[x]<<" "<<r[y]<<" u: "<<u[x]<<" "<<u[y]<<endl;
	if(x==y) return 0;
	if(dp[x][y]) return dp[x][y];
//	if(!vis[x][y]) return dp[x][y]=1e9;
	return dp[x][y]=min(min(min(dfs(d[x],d[y]),dfs(l[x],l[y])),dfs(r[x],r[y]) ),dfs(u[x],u[y]))+1;
}
void dfs0(int x,int y) {
//	cout<<x<<" "<<y<<endl;
	
	if(vis[x][y]) return ;
	vis[x][y]=1;
	dfs0(d[x],d[y]);
	dfs0(r[x],r[y]);
	dfs0(l[x],l[y]);
	dfs0(r[x],r[y]);
}
int main(){
//	fil();
	int n=read(),m=read(),q=read();
	for(int i=1;i<=m;i++) {
		int x=read(),y=read();
		mp[x][y]=1;
	} 
	for(int i=0;i<=n+1;i++) mp[0][i]=mp[i][0]=mp[n+1][i]=mp[i][n+1]=1;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			if(mp[i][j]) continue;
			int tag=0;
			for(int k=0;k<4;k++) {
				int nx=i+dx[k],ny=j+dy[k];
				if(mp[nx][ny]) tag=1;
			}
			if(tag) {
				trans[i][j]=++cnt;
				id[cnt]=pii(i,j);
			}
		}
	}
	
	for(int j=1;j<=cnt;j++) {
		int x=id[j].fi,y=id[j].se;
		for(int i=1;i<=n;i++) {
			if(mp[x+i][y]) {d[j]=trans[x+i-1][y];break;}
		}
		for(int i=1;i<=n;i++) {
			if(mp[x][y+i]) {r[j]=trans[x][y+i-1];break;}
		}
		for(int i=1;i<=n;i++) {
			if(mp[x-i][y]) {u[j]=trans[x-i+1][y];break;}
		}
		for(int i=1;i<=n;i++) {
			if(mp[x][y-i]) { l[j]=trans[x][y-i+1];break;}
		}
	}
	memset(dis,0x3f,sizeof dis);
		for(int i=1;i<=cnt;i++) {
		fd[d[i]]=i,fr[r[i]]=i,fu[u[i]]=i,fl[l[i]]=i;
	}
	bfs();


//	return 0;
	while(q--) {
		int a=read(),b=read(),c=read(),dd=read();
		if(a==c&&b==dd) {
			puts("0");continue;
		}
		int da=0,ua=0,la=0,ra=0,dc=0,uc=0,lc=0,rc=0;
		for(int i=1;i<=n;i++) {
			if(mp[a+i][b]&&!da) da=trans[a+i-1][b];
			if(mp[a-i][b]&&!ua) ua=trans[a-i+1][b];
			if(mp[a][b-i]&&!la) la=trans[a][b-i+1];
			if(mp[a][b+i]&&!ra) ra=trans[a][b+i-1];
		}
		for(int i=1;i<=n;i++) {
			if(mp[c+i][dd]&&!dc) dc=trans[c+i-1][dd];
			if(mp[c-i][dd]&&!uc) uc=trans[c-i+1][dd];
			if(mp[c][dd-i]&&!lc) lc=trans[c][dd-i+1];
			if(mp[c][dd+i]&&!rc) rc=trans[c][dd+i-1];
		}
		int ans=1e9+10;
		if(da==trans[a][b]&&dc==trans[c][dd]) {
			ans=min(ans,dfs(da,dc));
		}
		if(ua==trans[a][b]&&uc==trans[c][dd]) {
			ans=min(ans,dfs(ua,uc));
		}
		if(la==trans[a][b]&&lc==trans[c][dd]) {
			ans=min(ans,dfs(la,lc));
		}
		if(ra==trans[a][b]&&rc==trans[c][dd]) {
			ans=min(ans,dfs(ra,rc));
		}
		ans=min(ans,min(min(dfs(da,dc),dfs(ua,uc)),min(dfs(la,lc),dfs(ra,rc)))+1);
		if(ans>1e9-10) puts("-1");
		else cout<<ans<<"\n";
	}
	return 0;
}

