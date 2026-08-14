#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<string>
#include<cmath> 
using namespace std;

long long read(){
	char c = getchar(); long long a = 0, f = 1;
	while((c < '0' || c > '9') && c != '-')
		c = getchar();
	if(c == '-')
		f = -1, c = getchar();
	while(c >= '0' && c <= '9'){
		a = a * 10 + (c - '0');
		c = getchar();
	} return f * a;
}
//#define make_pair mk
//#define push_back pb
const int N = 110;
int kx[4] = {0, 0, 1, -1};
int ky[4] = {1, -1, 0, 0};
int n = 0, m = 0, maxhigh = 0;
int yt[N][N], hd[N * N], cnt = 0;
char vis[N][N];
int dfs(int x, int y, int hi){
	vis[x][y] = 1; int sum = 0;
	for(int kz = 0; kz <= 3; kz++){
		int xx = x + kx[kz], yy = y + ky[kz];
		if(xx <= 0 || xx > n || yy <= 0 || yy > m){
			vis[x][y] = 2;
			return 0;
		} if(yt[xx][yy] <= hi && !vis[xx][yy]){
			int z = dfs(xx, yy, hi);
			if(z == 0){
				vis[x][y] = 2;
				return 0;
			}
			sum += z;
		}
	} return sum + 1;
}
int main(){
	freopen("water.in", "r", stdin);
	freopen("water.out", "w", stdout);
	int T = read();
	while(T--){
		n = read(), m = read(), maxhigh = 0, cnt = 0;
		for(int i = 1; i <= n; i++){
			for(int j = 1; j <= m; j++){
				yt[i][j] = read();
				maxhigh = max(maxhigh, yt[i][j]);
			}
		} int ans = 0;
		for(int kh = 1; kh <= maxhigh; kh++){
			for(int xx = 1; xx <= n; xx++){
				for(int yy = 1; yy <= m; yy++){
					vis[xx][yy] = 0;
				}
			} for(int i = 1; i <= n; i++){
				for(int j = 1; j <= m; j++){
					if(yt[i][j] <= kh && !vis[i][j]){
						int z = dfs(i, j, kh);
//						cout << z << '\n';
						ans += z;
					}
				}
			}
//			cout << "------\n";
//			for(int i = 1; i <= n; i++){
//				for(int j = 1; j <= m; j++){
//					cout << (int)(vis[i][j]) << ' ';
//				} cout << '\n';
//			}
		} cout << ans << '\n';
	}
	return 0;
}
/*
1
3 6
3 3 4 4 4 2
3 1 3 2 1 4
7 3 1 6 4 1
*/
