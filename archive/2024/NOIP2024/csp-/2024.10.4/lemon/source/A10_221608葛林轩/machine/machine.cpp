#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <queue>
using namespace std;
// 电脑看不见，这题挂惨啦~ 
int cnt, lf[1000010], rt[1000010], minid[1000010], sum[1000010], lazy[1000010], maxn[1000010], aa[500010];
void pushup(int x)
{
	if (aa[minid[lf[x]]] > aa[minid[rt[x]]]) minid[x] = minid[rt[x]];
	sum[x] = sum[lf[x]] + sum[rt[x]];
	maxn[x] = max(maxn[lf[x]], maxn[rt[x]]);
}
void pushdown(int x, int l, int r)
{
	if (lazy[x] == -1) return;
	lazy[lf[x]] = lazy[rt[x]] = lazy[x];
	int m = (l + r) >> 1;
	minid[lf[x]] = l, minid[rt[x]] = m + 1;
	if (l == m) aa[l] = lazy[x];
	if (m + 1 == r) aa[r] = lazy[x];
	maxn[lf[x]] = maxn[rt[x]] = lazy[x];
	sum[lf[x]] = lazy[x] * (m - l + 1), sum[rt[x]] = lazy[x] * (r - m);
	lazy[x] = -1;
}
void build(int x, int l, int r)
{
	if (l == r)
	{
		minid[x] = l;
		maxn[x] = sum[x] = aa[l] = -1;
		return;
	}
	int m = (l + r) >> 1;
	lf[x] = ++cnt;
	build(lf[x], l, m);
	rt[x] = ++cnt;
	build(rt[x], m + 1, r);
	pushup(x);
}
int queryminid(int x, int l, int r, int a, int b)
{
	if (a <= l && r <= b) return minid[x];
	int m = (l + r) >> 1, s = 1e9, ret;
	pushdown(x, l, r);
	if (a <= m) 
	{
		int temp = queryminid(lf[x], l, m, a, b);
		if (s > aa[temp]) ret = temp, s = aa[temp];
	} 
	if (b > m) 
	{
		int temp = queryminid(rt[x], m + 1, r, a, b);
		if (s > aa[temp]) ret = temp, s = aa[temp];
	}
	return ret;
}
int querysum(int x, int l, int r, int a, int b)
{
	if (a <= l && r <= b) return sum[x];
	int m = (l + r) >> 1, s = 0;
	pushdown(x, l, r);
	if (a <= m) s += querysum(lf[x], l, m, a, b);
	if (b > m) s += querysum(rt[x], m + 1, r, a, b);
	return s;
}
int querymaxn(int x, int l, int r, int a, int b)
{
	if (a <= l && r <= b) return maxn[x];
	int m = (l + r) >> 1, s = -1e9;
	pushdown(x, l, r);
	if (a <= m) s = max(s, querymaxn(lf[x], l, m, a, b));
	if (b > m) s = max(s, querymaxn(rt[x], m + 1, r, a, b));
	return s;
}
void modify(int x, int l, int r, int a, int b, int c)
{
	if (a <= l && r <= b)
	{
		maxn[x] = c;
		lazy[x] = c;
		sum[x] = c * (r - l + 1);
		minid[x] = l;
		if (l == r) aa[l] = c;
		return;
	} 
	pushdown(x, l, r);
	int m = (l + r) >> 1;
	if (a <= m) modify(lf[x], l, m, a, b, c);
	if (b > m) modify(rt[x], m + 1, r, a, b, c);
	pushup(x);
}
struct Node
{
	int l, r;
};
queue<Node> Q;
int main()
{
	freopen("machine.in", "r", stdin);
	freopen("machine.out", "w", stdout);
	int n, q;
	scanf("%d%d", &n, &q);
	build(++cnt, 1, n);
	memset(lazy, -1, sizeof(lazy));
	while (q--)
	{
		int op;
		scanf("%d", &op);
		if (op)
		{
			int x;
			scanf("%d", &x);
			int t = querymaxn(1, 1, n, x, x);
			if (t == -1) puts("?");
			else printf("%d\n", t);
		}
		else
		{
			int l, r, res;
			scanf("%d%d%d", &l, &r, &res);
			if (!res)
			{
				modify(1, 1, n, l, r, 0);
				queue<Node> te;
				while (!Q.empty())
				{
					l = Q.front().l, r = Q.front().r;
					if (querymaxn(1, 1, n, l, r) != 1 && querysum(1, 1, n, l, r) == -1)
					{
						int pos = queryminid(1, 1, n, l, r);
						modify(1, 1, n, pos, pos, 1);
					}
					else te.push({l, r});
					Q.pop();
				}
				while (!te.empty())
				{
					Q.push(te.front());
					te.pop();
				}
			}
			else if (querymaxn(1, 1, n, l, r) != 1 && querysum(1, 1, n, l, r) == -1)
			{
				int pos = queryminid(1, 1, n, l, r);
				modify(1, 1, n, pos, pos, 1);
			}
			else Q.push({l, r});
		}
	}
	return 0;
}
