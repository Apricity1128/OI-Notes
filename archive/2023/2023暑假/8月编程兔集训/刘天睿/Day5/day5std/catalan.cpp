#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
int mod;
int n, f[2005][2005], as, i, j;
int main() {
	freopen("catalan.in", "r", stdin);
	freopen("catalan.out", "w", stdout);
	cin >> n >> mod;
	f[1][1] = 1;
	for(i = 2; i <= n + 1; i++)
		for(j = 1; j <= i; j++)
			f[i][j] = (f[i - 1][j] + f[i][j - 1]) % mod, (i + j) % 2 == 1 ? as = (as + f[i][j]) % mod : 0;
	cout << as;
	return 0;
}
