#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <string>
using namespace std;

int main()
{
	freopen("bracket.in", "r", stdin);
	freopen("bracket.out", "w", stdout);
	int t;
	scanf("%d", &t);
	while (t--)
	{
		int n;
		scanf("%d", &n);
		string s;
		cin >> s;
		long long ans = 0;
		for (int i = 1; i <= n; i++) 
			ans += 1ll * i * (n - i + 1);
		printf("%lld\n", ans);
	}
	return 0;
}
