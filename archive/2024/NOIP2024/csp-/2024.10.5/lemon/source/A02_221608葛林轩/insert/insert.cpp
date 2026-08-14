#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
using namespace std;
// 电脑看不见，这题挂惨啦~ 
long long f[5000010], a[5000010], g[5000010];
int q[10000010], st = 1, ed;
int main()
{
	freopen("insert.in", "r", stdin);
	freopen("insert.out", "w", stdout);
	int n, m;
	long long A;
	scanf("%d%d%lld", &n, &m, &A);
	for (int i = 1; i <= n; i++)
	{
		scanf("%lld", a + i);
		if (st <= ed && i - q[st] >= m - 1) st++;
		while (st <= ed && a[q[ed]] < a[i]) ed--;
		q[++ed] = i;
		if (i >= m - 1) f[i] = a[q[st]];
	}
	st = 1, ed = 0;
	for (int i = 1; i <= n; i++)
	{
		if (st <= ed && i - q[st] >= m) st++;
		while (st <= ed && a[q[ed]] < a[i]) ed--;
		q[++ed] = i;
		if (i >= m) g[i] = a[q[st]];
	}
	for (int i = m + 1; i <= n; i++) g[i] += g[i - 1];
	for (int i = m; i <= n; i++)
		f[i] = max(A, f[i]) + f[i - 1];
	long long ans = 0;
	for (int i = 1; i <= n + m - 1; i++) 
		ans = max(ans, g[max(i - m + 1, 0)] + g[n] - g[min(n, i)] + f[min(n, i)] - f[max(i - m, 0)]);
	printf("%lld\n", ans);
	return 0;
}
