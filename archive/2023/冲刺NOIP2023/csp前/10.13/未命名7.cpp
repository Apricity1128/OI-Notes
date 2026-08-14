#include<bits/stdc++.h>
#define il inline
#define re register
#define ll long long
#define ull unsigned ll
#define int ll
bool m1;
const int N = 2e3 + 5, inf = 0x3f3f3f3f;
const double pi = acos(-1);
il int R () {
    int s = 0, f = 1; char ch = getchar();
    while (!isdigit(ch)) f = (ch == '-') ? -1 : 1, ch = getchar();
    while (isdigit(ch)) s = (s << 3) + (s << 1) + (ch ^ 48), ch = getchar(); 
    return s * f; 
}
il void File () {
    freopen("protect.in", "r", stdin);
    freopen("protect.out", "w", stdout);
    return ;
}
int T, n, m, a[N], ans1, ans2, ans3, f[N][N];
il int cmp (int x, int y) {
    return x > y;
}
il void solve () {
    for (int i = 0; i <= n; i++) f[i][0] = 0;
    std :: sort(a + 1, a + 1 + n);
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            int pos = 0;
            for (int k = j; k >= 1; k--) {
                if (f[k - 1][i - 1] + (j - k + 1) * a[k] < f[j][i]) pos = k;
                f[j][i] = std :: min(f[j][i], f[k - 1][i - 1] + (j - k + 1) * a[k]);
            }
        }
    }
    ans3 = f[n][m];
    return ;
}
bool m2;
signed main () {
    File();
    T = R();
    while (T--) {
        std :: memset(a, 0, sizeof(a));
        std :: memset(f, 0x3f, sizeof(f));
        n = R(), m = R(), ans1 = ans2 = ans3 = 0;
        for (int i = 1; i <= n; i++) a[i] = R();
        solve();
        std :: sort(a + 1, a + 1 + n);
        for (int i = n; i >= n - m + 1; i--) ans1 += a[i];
        for (int i = 1; i <= m; i++) {
            int qwq = a[i];
            for (int j = i; j <= n; j++) ans2 += qwq, a[j] -= qwq;
        }
        printf("%lld\n", std :: min(ans1, std :: min(ans2, ans3)));
    }
    return 0;
}
