#include <cmath>
#include <cstring>
#include <iostream>
using namespace std;
using i64 = long long;
const int N = 25, P = 1e9 + 7, I2 = 5e8 + 4;
int T, n, m, k, t, v[N][N];
int main() {
  freopen("count.in", "r", stdin);
  freopen("count.out", "w", stdout);
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> T;
  while (T--) {
    memset(v, 0, sizeof(v));
    cin >> n >> m >> k >> t;
    for (int i = 1, x, y; i <= t; i++)
      cin >> x >> y, v[x][y] = true;
    if (n <= 20 && m <= 20) {
      int ans = 0;
      if (k == 2) {
        for (int x0 = 1; x0 <= n; x0++)
          for (int y0 = 1; y0 <= m; y0++) {
            if (v[x0][y0])
              continue;
            for (int x1 = 1; x1 <= n; x1++)
              for (int y1 = 1; y1 <= m; y1++) {
                if (x0 == x1 && y0 == y1)
                  continue;
                if (v[x1][y1])
                  continue;
                if (x0 == x1 && abs(y0 - y1) == 1)
                  continue;
                if (y0 == y1 && abs(x0 - x1) == 1)
                  continue;
                ++ans;
              }
          }
        ans /= 2;
      } else {
        for (int x0 = 1; x0 <= n; x0++)
          for (int y0 = 1; y0 <= m; y0++) {
            if (v[x0][y0])
              continue;
            for (int x1 = 1; x1 <= n; x1++)
              for (int y1 = 1; y1 <= m; y1++) {
                if (x0 == x1 && y0 == y1)
                  continue;
                if (v[x1][y1])
                  continue;
                if (x0 == x1 && abs(y0 - y1) == 1)
                  continue;
                if (y0 == y1 && abs(x0 - x1) == 1)
                  continue;
                for (int x2 = 1; x2 <= n; x2++)
                  for (int y2 = 1; y2 <= m; y2++) {
                    if (x0 == x2 && y0 == y2)
                      continue;
                    if (x1 == x2 && y1 == y2)
                      continue;
                    if (v[x2][y2])
                      continue;
                    if (x0 == x2 && abs(y0 - y2) == 1)
                      continue;
                    if (y0 == y2 && abs(x0 - x2) == 1)
                      continue;
                    if (x1 == x2 && abs(y1 - y2) == 1)
                      continue;
                    if (y1 == y2 && abs(x1 - x2) == 1)
                      continue;
                    ++ans;
                  }
              }
          }
        ans /= 6;
      }
      cout << ans << '\n';
    }
  }
}