#include <cstring>
#include <iostream>
using namespace std;
const int N = 2e6 + 5;
int n, a[N], ans = -1;
int main() {
  freopen("sequence.in", "r", stdin);
  freopen("sequence.out", "w", stdout);
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> n;
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1, x = 0x7fffffff; i <= n; i++) {
    x = min(x, a[i] - i + 1);
    ans = max(ans, a[i] - i - x);
  }
  for (int i = 1, x = 0x80000000; i <= n; i++) {
    x = max(x, a[i] + i - 1);
    ans = max(ans, x - a[i] - i);
  }
  cout << ans;
}