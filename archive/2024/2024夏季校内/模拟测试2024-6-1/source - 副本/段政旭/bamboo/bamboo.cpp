#include <cmath>
#include <iostream>
using namespace std;
using i64 = long long;
using f64 = double;
const int N = 105;
int n;
i64 m, a[N], maxh, ans;
int main() {
    freopen("bamboo.in", "r", stdin);
    freopen("bamboo.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i], maxh = max(maxh, a[i]);
    if (maxh <= 1e6)
        for (i64 k = 1; k <= maxh; k++) {
            i64 sum = 0;
            for (int i = 1; i <= n; i++) sum += (i64)ceil((f64)a[i] / k) * k - a[i];
            if (sum <= m) ans = max(ans, k);
        }
    else {
        i64 l = 1, r = 1e11;
        while (l < r) {
            i64 mid = (l + r + 1) >> 1, sum = 0;
            for (int i = 1; i <= n; i++) sum += (a[i] + mid - 1) / mid * mid - a[i];
            if (sum <= m) l = mid;
            else r = mid - 1;
        }
        ans = l;
    }
    cout << ans;
}