#include <algorithm>
#include <iostream>
#include <cstring>
#include <cstdio>
#include <cmath>
using namespace std;

const int N = 5e5 + 3, M = 21;
int n, m, a, ans, l, r, mid, sum, A[N], f[N][M], g[N][M], p[M];

inline int Gcd(const int &x, const int &y) {
	return y == 0 ? x : Gcd(y, x % y);
}

bool check(int len) {
	int q = log2(len--), k = n + 1 - p[q], j;
	for (int i = 1; i <= k; ++i) {
		j = i + len;
		if (min(f[i][q], f[j - p[q] + 1][q]) == Gcd(g[i][q], g[j - p[q] + 1][q]))
			return true;
	}
	return false;
}

char ch;
inline int read() {
	while (ch = getchar(), ch < '0' || ch > '9');
	int res = ch - 48;
	while (ch = getchar(), ch >= '0' && ch <= '9') res = res * 10 + ch - 48;
	return res;
}

char s[10];
inline void print(int x) {
	int res = 0;
	if (x == 0) putchar('0');
	while (x) {
		s[++res] = x % 10;
		x /= 10;
	}
	for (int i = res; i; --i) putchar(s[i] + '0');
	putchar(' ');
	return ;
}

int main() {
	freopen("pair.in", "r", stdin);
	freopen("pair.out", "w", stdout);
	n = read(); m = log2(n);
	for (int i = 1; i <= n; ++i) {
		a = read();
		f[i][0] = g[i][0] = a;
	}
	for (int i = 0; i <= m; ++i) p[i] = 1 << i;
	for (int j = 1; j <= m; ++j) {
		int k = n + 1 - p[j];
		for (int i = 1; i <= k; ++i) {
			f[i][j] = min(f[i][j - 1], f[i + p[j - 1]][j - 1]);
			g[i][j] = Gcd(g[i][j - 1], g[i + p[j - 1]][j - 1]);
		}
	}
	l = 1; r = n;
	while (l <= r) {
		mid = l + r >> 1;
		if (check(mid)) l = mid + 1;
		else 	r = mid - 1;
	}
	ans = r;
	if (ans == 1) {
		printf("%d %d\n", n, 0);
		for (int i = 1; i < n; ++i)
			print(i);
		printf("%d\n", n);
	}
	else {
		int q = log2(ans--), k = n + 1 - p[q], j;
		for (int i = 1; i <= k; ++i) {
			j = i + ans;
			if (min(f[i][q], f[j - p[q] + 1][q]) == Gcd(g[i][q], g[j - p[q] + 1][q]))
				A[++sum] = i;
		}
		printf("%d %d\n", sum, ans);
		for (int i = 1; i < sum; ++i)
			print(A[i]);
		printf("%d\n", A[sum]);
	}
	fclose(stdin); fclose(stdout);
	return 0;
}
