#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<string>
#include<vector>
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
const int N = 300010;
int ver[N * 2], head[N], nxt[N * 2], edge[N * 2], tot = 0;
inline void add(int x, int y, int z){
	ver[++tot] = y;
	edge[tot] = z;
	nxt[tot] = head[x];
	head[x] = tot;
} struct node{
	int x, y, z;
}dat[N];
int n = 0, m = 0;
int vis[N];
int fa[N];
int find(int x){
	if(fa[x] == x)
		return x;
	fa[x] = find(fa[x]);
	return fa[x];
}
int dfs(int x){
//	cout << x << ":";
	vis[x] = 1;
	int sum = 0;
	for(int i = head[x]; ~i; i = nxt[i]){
		if(!vis[ver[i]]){
//			cout << ver[i] << ' ' << edge[i] << '\n';
			sum += edge[i];
//			cout << "?????" << edge[i] << ' ' << sum << '\n';
			sum += dfs(ver[i]);
		}
	}
//	cout << "!!!!!!" << sum << '\n';
	return sum;
}
void work_bl(){
	int mint = 0, cnt = 0;
	for(int i = 1; i <= m; i++){
		if(find(dat[i].x) != find(dat[i].y)) mint += dat[i].z, fa[find(dat[i].x)] = fa[find(dat[i].y)], cnt++;
		if(cnt == n - 1) break;
	}
//	cout << "ans:" << mint << '\n';
	for(int i = 1; i <= n; i++){
		memset(vis, 0, sizeof(vis));
		int z = dfs(i);
//		cout << "\n???" << z << '\n';
		cout << (z == mint ? 1 : 0);
	} cout << '\n';
	return ;
}
int main(){
	freopen("tree.in", "r", stdin);
	freopen("tree.out", "w", stdout);
	int T = read();
	while(T--){
		memset(head, -1, sizeof(head));
		n = read(), m = read();
		for(int i = 1; i <= m; i++){
			dat[i].x = read(), dat[i].y = read(), dat[i].z = i;
		} for(int i = m; i >= 1; i--){
			add(dat[i].x, dat[i].y, dat[i].z), add(dat[i].y, dat[i].x, dat[i].z);
		}
			for(int i = 1; i <= n; i++){
				fa[i] = i;
			}
			work_bl();
	}
	return 0;
}
/*
2
5 5
1 2
3 5
1 3
3 2
4 2
10 11
1 2
2 5
3 4
4 2
8 1
4 5
10 5
9 5
8 2
5 7
4 6
*/
