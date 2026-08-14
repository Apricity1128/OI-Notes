#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
using namespace std;
struct Edge
{
	int u, v;
}e[1000010];
struct Node
{
	int to, w;
};
bool vis[1000010];
int f[200010];
bool v[200010];
int find(int x)
{
	if (x != f[x]) f[x] = find(f[x]);
	return f[x];
}
vector<Node> g[200010];
bool fff;
void dfs(int x)
{
	if (!fff) return;
	v[x] = true;
	for (int i = 0; i < g[x].size(); i++)
	{
		int y = g[x][i].to;
		if (!v[y])
		{
			if (!vis[g[x][i].w])
			{
				fff = false;
				return;
			}
			dfs(y);
		}
	}
}
bool solve(int x)
{
	memset(v, false, sizeof(v));
	fff = true;
	dfs(x);
	return fff;
}
bool cmp(Node t1, Node t2)
{
	return t1.w < t2.w;
}
int main()
{
	freopen("tree.in", "r", stdin);
	freopen("tree.out", "w", stdout);
	int t;
	scanf("%d", &t);
	while (t--)
	{
		int n, m;
		scanf("%d%d", &n, &m);
		for (int i = 1; i <= n; i++)
			g[i].clear();
		for (int i = 1; i <= m; i++)
		{
			vis[i] = false;
			scanf("%d%d", &e[i].u, &e[i].v);
			g[e[i].u].push_back({e[i].v, i});
			g[e[i].v].push_back({e[i].u, i});
		}
		for (int i = 1; i <= n; i++) 
		{
			f[i] = i;
			sort(g[i].begin(), g[i].end(), cmp);
		}
		for (int i = 1; i <= m; i++)
		{
			int fu = find(e[i].u), fv = find(e[i].v);
			if (fu != fv)
			{
				vis[i] = true;
				f[fu] = fv;
			}
		}
		for (int i = 1; i <= n; i++)
			printf("%d", solve(i));
		puts("");
	}
	return 0;
}
