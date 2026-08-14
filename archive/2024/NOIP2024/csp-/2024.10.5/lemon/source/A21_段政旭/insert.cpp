#include <iostream>
using namespace std;
using i64 = long long;
const int N = 5e6 + 5;
int n, m, A, a[N], q[N], l[N], r[N], w0[N], w1[N];
i64 s0[N], s1[N], ans;
int main() {
  freopen("insert.in", "r", stdin);
  freopen("insert.out", "w", stdout);
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> n >> m >> A;
  for (int i = 1; i <= n; i++) cin >> a[i];
  for (int i = 1, l = 0, r = 0; i <= n; i++) {
    while (l < r && q[l] + m - 1 < i) ++l;
    while (l < r && a[q[r - 1]] < a[i]) --r;
    q[r++] = i;
    if (i - m + 1 >= 1) w0[i - m + 1] = a[q[l]];
  }
  for (int i = 1, l = 0, r = 0; i <= n; i++) {
    while (l < r && q[l] + m - 2 < i) ++l;
    while (l < r && a[q[r - 1]] < a[i]) --r;
    q[r++] = i;
    if (i - m + 2 >= 1) w1[i - m + 2] = a[q[l]];
  }
  for (int i = 1; i <= n; i++)
    s0[i] = s0[i - 1] + w0[i], s1[i] = s1[i - 1] + w1[i];
  l[0] = 0, r[n + 1] = n + 1;
  for (int i = 1; i <= n; i++) l[i] = a[i] > A ? i : l[i - 1];
  for (int i = n; i >= 1; i--) r[i] = a[i] > A ? i : r[i + 1];
  for (int i = 0; i <= n; i++) {
    int cl = i - l[i], cr = r[i + 1] - i - 1;
    cl = min(cl, m - 1), cr = min(cr, m - 1);
    i64 sum = 0;
    if (i - m + 1 >= 1) sum += s0[i - m + 1];
    if (n - m + 1 >= i) sum += s0[n - m + 1] - s0[i];
    int cx = m - 1 - cr;
    if (cl > cx)
      sum += s1[max(i - cl, 0)] - s1[max(i - m + 1, 0)] + (i64)A * (cl - cx);
    else
      sum += s1[i] - s1[max(i - m + 1, 0)];
    if (i + m - 1 <= n) sum += max(A, w1[i + 1]);
    ans = max(ans, sum);
  }
  cout << ans;
}