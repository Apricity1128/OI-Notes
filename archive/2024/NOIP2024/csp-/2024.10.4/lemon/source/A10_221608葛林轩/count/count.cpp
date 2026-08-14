#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
using namespace std;
// 骗分过样例.jpg 
int x[20010], y[20010];
int vis[30][30];
int n, m, k, t, ans1;
const int mod = 1e9 + 7;
void dfs(int i, int j, int c)
{
	if (c == k)
	{
		ans1++;
		return;
	}
	if (i > n) return;
	int nexti = i, nextj = j + 1;
	if (nextj > m) nexti = i + 1, nextj = 1;
	if (vis[i][j]) 
	{
		dfs(nexti, nextj, c);
		return;
	}
	if (i < n) vis[i + 1][j]++;
	if (j < m) vis[i][j + 1]++;
	dfs(nexti, nextj, c + 1);
	if (i < n) vis[i + 1][j]--;
	if (j < m) vis[i][j + 1]--;
	dfs(nexti, nextj, c);
}
int main()
{
	freopen("count4.in", "r", stdin);
	freopen("count.out", "w", stdout);
	int T;
	scanf("%d", &T);
	while (T--)
	{
		scanf("%d%d%d%d", &n, &m, &k, &t);
		memset(vis, 0, sizeof(vis));
		for (int i = 1; i <= t; i++) 
		{
			scanf("%d%d", x + i, y + i);
			if (n <= 1000 && m <= 1000) vis[x[i]][y[i]]++;
		}
		if (n <= 20 && m <= 20)
		{
			ans1 = 0;
			dfs(1, 1, 0);
			printf("%d\n", ans1);
		}
		else if (k == 2 && n <= 1000 && m <= 1000)
		{
			long long ans2 = 0;
			for (int i = 1; i <= n; i++)
				for (int j = 1; j <= m; j++)
					if (!vis[i][j])
					{
						int cnt = vis[i - 1][j] + vis[i][j - 1] + vis[i + 1][j] + vis[i][j + 1];
						int temp = 4;
						if (i == 1 || i == n)
							if (j == 1 || j == m) temp = 2;
							else temp = 3;
						else if (j == 1 || j == m) temp = 3;
						if (n == 1 || m == 1) temp--;
						ans2 += n * m - t - temp + cnt - 1;
					}
			printf("%d\n", ans2 / 2 % mod);
		}
	}
	return 0;
}
