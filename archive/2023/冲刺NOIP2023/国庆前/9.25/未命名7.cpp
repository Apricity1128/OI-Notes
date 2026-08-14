#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using i128 = __int128;
using u128 = unsigned __int128;
template <typename T>
void chkmax(T &x, const T &y) {
    if (x < y)
        x = y;
}
template <typename T>
void chkmin(T &x, const T &y) {
    if (y < x)
        x = y;
}
constexpr int MAXN = 1e4 + 10, D = 1112, MOD = 993244353;
void inc(int &x, int y) { x += y, x >= MOD && (x -= MOD); }
int add(int x, int y) { return x += y, x >= MOD ? x - MOD : x; }
int sub(int x, int y) { return x -= y, x < 0 ? x + MOD : x; }
int adj(int x) { return x < 0 ? x + MOD : x; }
bool cmp(char x, char y) { return x == '?' || y == '?' || x == y; }
int n, dp[MAXN][2780];
char st[MAXN];
int main() {
    freopen("lycoris.in", "r", stdin);
    freopen("lycoris.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> (st + 1);
    dp[0][D] = 1;
    for (int i = 1; i <= n; ++i) {
        bool sakana = (i >= 6 && equal(st + i - 5, st + i + 1, "sakana", cmp));
        bool chinanago = (i >= 9 && equal(st + i - 8, st + i + 1, "chinanago", cmp));
        int mini = D - min(i / 9, (n - i) / 6);
        int maxi = D + min(i / 6, (n - i) / 9);
        for (int j = mini; j <= maxi; ++j) {
            if (st[i] == '?') {
                dp[i][j] = ((dp[i - 1][j] * 26ll + (sakana ? dp[i - 6][j - 1] - dp[i - 6][j] : 0) +
                                (chinanago ? dp[i - 9][j + 1] - dp[i - 9][j] : 0)) %
                               MOD);
            } else {
                if (sakana) {
                    dp[i][j] = add(dp[i - 6][j - 1], sub(dp[i - 1][j], dp[i - 6][j]));
                } else if (chinanago) {
                    dp[i][j] = add(dp[i - 9][j + 1], sub(dp[i - 1][j], dp[i - 9][j]));
                } else {
                    dp[i][j] = dp[i - 1][j];
                }
            }
        }
    }
    cout << dp[n][D] << "\n";
    return 0;
}
