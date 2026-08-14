#include <iostream>
#include <algorithm>
using ll = long long;
const int sz = 3e4 + 10;
const ll mod = 998244353;
ll a[sz], p[sz], ans[sz][110];
ll phi(ll x) {
    ll ans = x;
    for (int i = 2; i * i <= x; i++) {
        if (x % i != 0)
            continue;
        ans = ans / i * (i - 1);
        while (x % i == 0) x /= i;
    }
    if (x > 1)
        ans = ans / x * (x - 1);
    return ans;
}
ll qpow(ll base, ll exp, ll mod) {
    ll ans = 1;
    while (exp != 0) {
        if (exp & 1) {
            ans = ans * base;
            if (ans >= mod)
                ans = ans % mod + mod;
        }
        base = base * base, exp >>= 1;
        if (base >= mod)
            base = base % mod + mod;
    }
    return ans;
}
ll power(int l, int r, int mod) {
    if (l == r || p[mod] == 1) {
        if (a[l] >= p[mod])
            return a[l] % p[mod] + p[mod];
        else
            return a[l];
    }
    if (a[l] == 1)
        return 1;
    return qpow(a[l], power(l + 1, r, mod + 1), p[mod]);
}
int n;
struct BIT {
    ll sum[sz];
    int lowbit(int x) { return x & -x; }
    void add(int p, ll val) {
        for (int i = p; i <= n; i += lowbit(i)) sum[i] = (sum[i] + val + mod) % mod;
    }
    ll query(int p) {
        ll res = 0;
        for (int i = p; i > 0; i -= lowbit(i)) res = (res + sum[i]) % mod;
        return res;
    }
} f;
int main() {
    freopen("zote.in", "r", stdin);
//    freopen("zote.out", "w", stdout);
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cin >> n;
    for (int i = 1; i <= n; i++) std::cin >> a[i];
    p[0] = mod;
    for (int i = 1; i <= n; i++) p[i] = phi(p[i - 1]);
    for (int i = 1; i <= n; i++)
        for (int j = 0; j <= 30 && i + j <= n; j++) ans[i][j] = power(i, i + j, 0);
        
	  for (int i = 1; i <= n; i++)
        for (int j = 0; j <= 30 && i + j <= n; j++)  {
        	std::cout<<i<<" "<<i+j<<" ";
        	std::cout<<power(i,i+j,0)%mod<<std::endl;;
		}
    for (int i = 1; i <= n; i++)
        f.add(i, ans[1][std::min(i - 1, 30)]), f.add(i + 1, -ans[1][std::min(i - 1, 30)]);
    ll g = 1;
    for (int i = 1; i <= n; i++) {
        ll curf = f.query(i);
        for (int j = 0; j <= 30 && i + j < n; j++) {
            ll delta = (curf + ans[i + 1][j] * g) % mod;
            f.add(i + j + 1, delta), f.add(i + j + 2, -delta);
        }
        f.add(i + 32, (curf + ans[i + 1][30] * g) % mod);
        g = g * 2 % mod;
        std::cout<<f.query(i)<<std::endl;
    }
    std::cout << f.query(n) << "\n";
    return 0;
}
