#include<bits/stdc++.h>
#define ll long long
#define IOS ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define file(x) freopen(x ".in","r",stdin),freopen(x ".out","w",stdout)
#define inf 0x3f3f3f3f
using namespace std;
int n,m;
int h[105][105];
int hh[10006],tot;
bool vis[105][105];
int dx[] = {1,-1,0,0};
int dy[] = {0,0,1,-1};
inline void dfs(int u,int v){
	vis[u][v] = 1;
	for(int i = 0;i < 4;i ++){
		int x = u + dx[i],y = v + dy[i];
		if(x < 0 || x > n+1 || y < 0 || y > m+1 || h[x][y] != 0 || vis[x][y])continue;
		dfs(x,y);
	}
}
inline void work(){
	cin >> n >> m;
	int ans = 0,maxh = 0;tot = 0;
	for(int i = 1;i <= n;i ++)for(int j = 1;j <= m;j ++){cin >> h[i][j];hh[++tot] = h[i][j];}
	sort(hh+1,hh+1+tot);
	int top = unique(hh,hh+tot) - hh;
	for(int i = 1;i <= n;i ++)for(int j = 1;j <= m;j ++)h[i][j] = lower_bound(hh,hh+top,h[i][j]) - hh;
	for(int H = 1;H < top;H ++){
		int delta = hh[H] - hh[H-1];
		for(int i = 0;i <= n+1;i ++)for(int j = 0 ;j <= m+1;j ++)ans += delta * (h[i][j] == 0),vis[i][j] = 0;
		dfs(0,0);
		for(int i = 0;i <= n+1;i ++)for(int j = 0;j <= m+1;j ++)ans -= delta * vis[i][j];
		for(int i = 1;i <= n;i ++)for(int j = 1;j <= m;j ++)h[i][j] = max(0,h[i][j] - 1);
	}	 
	cout << ans << endl;
}
int main(){
	file("water");
	IOS;int T;cin >> T;
	while(T --)work();
	return 0;
}

