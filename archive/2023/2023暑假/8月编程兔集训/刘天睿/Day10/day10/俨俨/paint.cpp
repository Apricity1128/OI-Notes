#include <iostream>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <queue>
#include <algorithm>
using namespace std;
const int mod = 998244353;
int as, n, m;
int fc[1000005], iv[1000005];
inline int MOD(int x) {
	return x >= mod ? x - mod : x;
}
inline int qpow(int a, int b) {
	int as = 1;
	for(; b; a = 1ll * a * a % mod, b >>= 1) if(b & 1) as = 1ll * as * a % mod;
	return as;
}
void init() {
	fc[0] = iv[0] = 1;
	for(int i = 1; i <= 1000000; ++i) fc[i] = 1ll * fc[i - 1] * i % mod;
	iv[1000000] = qpow(fc[1000000], mod - 2);
	for(int i = 999999; i >= 1; --i) iv[i] = 1ll * iv[i + 1] * (i + 1) % mod;
}
int C(int n, int m) {
	return 1ll * fc[n] * iv[m] % mod * iv[n - m] % mod;	
}
int main() {
//	freopen("paint10.in", "r", stdin);
//	freopen("paint10.out", "w", stdout);
	init();
	scanf("%d%d", &n, &m);
	for(int i = 1; i <= n; ++i) {
		as = MOD(as + 1ll * qpow(mod - 2, i - 1) * C(n, i) % mod * qpow(2, 1ll * (n - i) * m % (mod - 1) + i) % mod);
	}
	for(int i = 1; i <= m; ++i) {
		as = MOD(as + 1ll * qpow(mod - 2, i - 1) * C(m, i) % mod * qpow(2, 1ll * (m - i) * n % (mod - 1) + i) % mod);		
	}
	for(int i = 1; i <= n; ++i) {
		int ls = qpow(2, n - i); 
		as = MOD(as + 1ll * C(n, i) * qpow(mod - 2, i - 1) % mod * 2 % mod * MOD(mod + qpow(ls - 2, m) - qpow(ls, m)) % mod);
	} 
	cout << as << endl;
	return 0;
}
