#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<string>
#include<cmath>
using namespace std;

int read(){
	char c = getchar(); int f = 1, a = 0;
	while(c != '-' && (c > '9' || c < '0'))
		c = getchar();
	if(c == '-')
		f = -1, c = getchar();
	while(c >= '0' && c <= '9')
		a = a * 10 + (c - '0'), c = getchar();
	return f * a;
}
const int N = 20010;
//int ver[N * 2], head[N], nxt[N * 2], tot = 0;
//inline void add(int x, int y){
//	ver[++tot] = y;
//	nxt[tot] = head[x];
//	head[x] = tot;
//}
int tu[510][510];
const int mod = 1e9+7;
//int dfs(int x, int y){
//	
//}
int kx[4] = {0, 1, 0, -1};
int ky[4] = {1, 0, -1, 0};
int main(){
	freopen("count.in", "r", stdin);
	freopen("count.out", "w", stdout);
	int T = read();
	cout.tie(0);
	while(T--){
		memset(tu, 0, sizeof(tu));
		int n = read(), m = read(), nm = n * m, k = read(), t = read();
		for(int i = 0; i <= n + 1; i++){
			tu[i][0] = 1, tu[i][m + 1] = 1;
		} for(int i = 0; i <= n + 1; i++){
			tu[0][i] = 1, tu[n + 1][i] = 1;
		}
		for(int i = 1; i <= t; i++){
			int x = read(), y = read();
			tu[x][y] = 1;
		}
		if(k == 2){
			int ans = 0;
			for(int i = 1; i <= n; i++){
				for(int j = 1; j <= m; j++){
					if(!tu[i][j]){
						int z = t + 1;
						for(int zz = 0; zz < 4; zz++){
							int xx = i + kx[zz], yy = j + ky[zz];
							if(!tu[xx][yy]){
//								cout << xx << ' ' << yy << '\n';
								z++;
							}
						}
//						cout << z << '\n';
						ans = (ans + nm - z) % mod;
					}
				}
			} cout << ans << '\n';
		}
		if(k == 3){
			int ans = 0;
			for(int i = 1; i <= n; i++){
				for(int j = 1; j <= m; j++){
					if(!tu[i][j]){
						int z = k;
						for(int zz = 0; zz < 4; zz++){
							int xx = i + kx[zz], yy = j + ky[zz];
							if(!tu[xx][yy]){
								z++;
							}
						} ans = (ans + nm - z) % mod;
					}
				}
			} cout << ans << '\n';
		}
	}
	return 0;
}
/*
10
2 4 2 4
1 1
1 3
2 1
2 4
2 4 3 3
1 2
2 3
1 4
1 1 3 0
3 4 2 0
3 2 2 1
1 2
4 2 3 0
2 3 2 0
5 4 3 3
2 4
1 3
1 1
4 5 2 2
1 4
2 1
3 1 2 0
*/ 
