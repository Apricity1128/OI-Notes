#include <iostream>
#include <cstring>
#include <cstdio>
#include <algorithm>

using namespace std;

const int N = 2e5 + 10, M = 1e7 + 1;

inline int read ()
{
	int x = 0, y = 1;
	char c = getchar ();
	while (c < '0' || c > '9')
	{
		if (c == '-')
			y = -1;
		c = getchar ();
	}
	
	while (c <= '9' && c >= '0')
	{
		x = x * 10 + c - '0';
		c = getchar ();
	}
	
	return x * y;
}

int n, q;
int a[N];
bool pr[N], ptwo[N];
int pri[M >> 1], now;
bool vis[M];
int prs[N], pts[N];

signed main ()
{
	freopen ("destroy.in", "r", stdin);
	freopen ("destroy.out", "w", stdout);
	n = read (), q = read ();
	for (int i = 1; i <= n; i ++ )
		a[i] = read ();
	
	for (int i = 2; i <= M; i ++ )
	{
		if (! vis[i]) pri[ ++ now] = i;
		for (int j = 1; j <= now && pri[j] * i <= M; j ++ )
		{
			vis[pri[j] * i] = 1;
			if (i % pri[j] == 0) break;
		}
	}
	vis[1] = 0;
	
//	for (int i = 1; i <= 100; i ++ )
//	{
//		if (! vis[i])
//			cout << i << endl;
//	}
	
	for (int i = 1; i <= n; i ++ )
	{
		if (a[i] == 1)
		{
			pr[i] = 0;
			ptwo[i] = 0;
		}
		//cout << vis[a[i]] << " " << a[i] << endl;
		else if (! vis[a[i]])
		{
			pr[i] = 1;
			ptwo[i] = 0;
		}
		else
		{
			int tot = a[i], ans = 0;
			for (int j = 1; j <= a[i]; j ++ )
			{
				if (tot % pri[j] == 0)
				{
					ans ++ ;
					tot /= pri[j];
				}
				else if (tot / pri[j] < 1)
					break;
			}
			if (ans > 1)
				pr[i] = 0, ptwo[i] = 1;
			else if (ans > 0)
				pr[i] = 1, ptwo[i] = 0;
		}
	}
	
	for (int i = 1; i <= n; i ++ )
	{
		prs[i] = prs[i - 1] + pr[i];
		pts[i] = pts[i - 1] + ptwo[i];
	}
	while (q -- )
	{
		int l = read (), r = read ();
		int ansp = prs[r] - prs[l - 1], anst = pts[r] - pts[l - 1];
		int ans = r - l + 1;
		
		if (anst == 0 && ansp <= 1)
		{
			puts ("-1");
			continue;
		}
		
		//cout << ansp << " " << anst << endl;;
		
		if (ansp & 1)
			ans = ans - ansp - anst + ansp / 2 + 1;
		else 
			ans = ans - ansp - anst + ansp / 2;
		cout << ans << endl;
	}
	return 0;
}
