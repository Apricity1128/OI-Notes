#include <cstring>
#include <iostream>
using namespace std;
using i64 = long long;
const int N = 1e7 + 5, P = 1e9 + 7;
int t, a, b, c, d, p[N], cnt;
bool vis[N];
int qpow(int a, int b) {
    int ret = 1;
    for (; b; b >>= 1, a = (i64)a * a % P)
        if (b & 1) ret = (i64)ret * a % P;
    return ret;
}
int calc(int n, int x) {
    int ret = 0;
    for (i64 i = x; i <= n; i *= x) ret += n / i;
    return ret;
}
int calc(int l, int r, int x) { return calc(r, x) - calc(l - 1, x); }
int main() {
    freopen("permutation.in", "r", stdin);
    freopen("permutation.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> t;
    for (int i = 2; i <= 1e7; i++) {
        if (!vis[i]) p[++cnt] = i;
        for (int j = 1; j <= cnt && i * p[j] <= 1e7; j++) {
            vis[i * p[j]] = true;
            if (i % p[j] == 0) break;
        }
    }
    while (t--) {
        cin >> a >> b >> c >> d;
        int ans = 1;
        for (int i = 1; i <= cnt; i++)
            ans = (i64)ans * qpow(p[i], min(calc(a, b, p[i]), calc(c, d, p[i]))) % P;
        cout << ans << '\n';
    }
}