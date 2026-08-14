#include <iostream>
using namespace std;
using i64 = long long;
const int N = 7e5 + 5;
int n, A, B, C, a[N], b[N], c[N], mina[N], minb[N], max0[N];
i64 mina_sum[N], ans;
int main() {
    freopen("card.in", "r", stdin);
    freopen("card.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> A >> B >> C;
    for (int i = 1; i <= n; i++) cin >> a[i] >> b[i] >> c[i];
    for (int i = 1; i <= A; i++) mina[i] = C;
    for (int i = 1; i <= B; i++) minb[i] = C;
    for (int i = 1; i <= n; i++) {
        mina[a[i]] = min(mina[a[i]], C - c[i]);
        minb[b[i]] = min(minb[b[i]], C - c[i]);
        max0[b[i]] = max(max0[b[i]], a[i]);
    }
    for (int i = A - 1; i >= 1; i--) mina[i] = min(mina[i], mina[i + 1]);
    for (int i = B - 1; i >= 1; i--) minb[i] = min(minb[i], minb[i + 1]);
    for (int i = B - 1; i >= 1; i--) max0[i] = max(max0[i], max0[i + 1]);
    for (int i = 1; i <= A; i++) mina_sum[i] = mina_sum[i - 1] + mina[i];
    for (int i = 1; i <= B; i++) {
        int l = 1, r = A;
        if (mina[A] <= minb[i]) l = A + 1;
        else
            while (l < r) {
                int mid = (l + r) >> 1;
                if (mina[mid] > minb[i]) r = mid;
                else l = mid + 1;
            }
        l = max(l, max0[i] + 1);
        ans += mina_sum[l - 1] - mina_sum[max0[i]] + (i64)(A - l + 1) * minb[i];
    }
    cout << ans;
}