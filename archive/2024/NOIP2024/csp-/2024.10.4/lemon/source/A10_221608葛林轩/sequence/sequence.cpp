#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
using namespace std;
// 签到题不会做，这辈子没力（悲 
int pmax[2000010][25], pmin[2000010][25];
int querymax(int l, int r)
{
	int t = log2(r - l + 1);
	return max(pmax[l][t], pmax[r - (1 << t) + 1][t]);
}
int querymin(int l, int r)
{
	int t = log2(r - l + 1);
	return min(pmin[l][t], pmin[r - (1 << t) + 1][t]);
}
int main()
{
	freopen("sequence.in", "r", stdin);
	freopen("sequence.out", "w", stdout);
	int n;
	scanf("%d", &n);
	for (int i = 1; i <= n; i++)
	{
		scanf("%d", &pmax[i][0]);
		pmin[i][0] = pmax[i][0];
	}
	for (int j = 1; (1 << j) <= n; j++)
		for (int i = 1; i + (1 << j - 1) <= n; i++)
		{
			pmax[i][j] = max(pmax[i][j - 1], pmax[i + (1 << j - 1)][j - 1]);
			pmin[i][j] = min(pmin[i][j - 1], pmin[i + (1 << j - 1)][j - 1]);
		}
	int ans = -1;
	for (int l = 1; l <= n; l++)
		for (int r = l; r <= n; r++)
			ans = max(ans, querymax(l, r) - querymin(l, r) - r + l - 1);
	printf("%d\n", ans);
	return 0;
}
/*
#1:
8
1 4 3 5 5 4 6 2

2
#2:
10
2 5 2 5 6 7 2 6 4 7

3
*/
