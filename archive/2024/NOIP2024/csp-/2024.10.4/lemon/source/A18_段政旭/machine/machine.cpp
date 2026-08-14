#include <cstring>
#include <iostream>
using namespace std;
const int N = 5e5 + 5;
int n, q;
namespace seg1 {
int v[N << 2], t[N << 2];
void pushup(int rt) { v[rt] = v[rt << 1] + v[rt << 1 | 1]; }
void push(int rt, int l, int r) { v[rt] = r - l + 1, t[rt] = true; }
void pushdown(int rt, int l, int r) {
  if (!t[rt])
    return;
  int mid = (l + r) >> 1;
  push(rt << 1, l, mid);
  push(rt << 1 | 1, mid + 1, r);
  t[rt] = false;
}
void update(int rt, int l, int r, int x, int y) {
  if (y < l || r < x)
    return;
  if (x <= l && r <= y)
    return push(rt, l, r);
  pushdown(rt, l, r);
  int mid = (l + r) >> 1;
  update(rt << 1, l, mid, x, y);
  update(rt << 1 | 1, mid + 1, r, x, y);
  pushup(rt);
}
int query(int rt, int l, int r, int x) {
  if (x < l || r < x)
    return 0;
  if (l == r)
    return v[rt];
  pushdown(rt, l, r);
  int mid = (l + r) >> 1;
  return query(rt << 1, l, mid, x) + query(rt << 1 | 1, mid + 1, r, x);
}
int querypre(int rt, int l, int r, int x, int y) {
  if (y < l || r < x)
    return 0;
  int mid = (l + r) >> 1;
  if (l == r)
    return v[rt] ? 0 : l;
  pushdown(rt, l, r);
  if (x <= l && r <= y) {
    if (v[rt << 1 | 1] < r - mid)
      return querypre(rt << 1 | 1, mid + 1, r, x, y);
    else
      return querypre(rt << 1, l, mid, x, y);
  }
  return max(querypre(rt << 1, l, mid, x, y),
             querypre(rt << 1 | 1, mid + 1, r, x, y));
}
int querynxt(int rt, int l, int r, int x, int y) {
  if (y < l || r < x)
    return n + 1;
  int mid = (l + r) >> 1;
  if (l == r)
    return v[rt] ? n + 1 : l;
  pushdown(rt, l, r);
  if (x <= l && r <= y) {
    if (v[rt << 1] < mid - l + 1)
      return querynxt(rt << 1, l, mid, x, y);
    else
      return querynxt(rt << 1 | 1, mid + 1, r, x, y);
  }
  return min(querynxt(rt << 1, l, mid, x, y),
             querynxt(rt << 1 | 1, mid + 1, r, x, y));
}
}; // namespace seg1
namespace seg2 {
int v[N << 2];
void build() { memset(v, 0x3f, sizeof(v)); }
void pushup(int rt) { v[rt] = min(v[rt << 1], v[rt << 1 | 1]); }
void push(int rt, int k) { v[rt] = min(v[rt], k); }
void update(int rt, int l, int r, int x, int k) {
  if (x < l || r < x)
    return;
  if (l == r)
    return push(rt, k);
  int mid = (l + r) >> 1;
  update(rt << 1, l, mid, x, k);
  update(rt << 1 | 1, mid + 1, r, x, k);
  pushup(rt);
}
int query(int rt, int l, int r, int x, int y) {
  if (y < l || r < x)
    return n + 1;
  if (x <= l && r <= y)
    return v[rt];
  int mid = (l + r) >> 1;
  return min(query(rt << 1, l, mid, x, y),
             query(rt << 1 | 1, mid + 1, r, x, y));
}
} // namespace seg2
int main() {
  freopen("machine.in", "r", stdin);
  freopen("machine.out", "w", stdout);
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> n >> q;
  seg2::build();
  for (int i = 1, t, l, r, x; i <= q; i++) {
    cin >> t;
    if (t == 0) {
      cin >> l >> r >> x;
      if (x == 0)
        seg1::update(1, 1, n, l, r);
      else
        seg2::update(1, 1, n, l, r);
    } else {
      cin >> x;
      if (seg1::query(1, 1, n, x)) {
        cout << "0\n";
        continue;
      }
      int l = seg1::querypre(1, 1, n, 1, x - 1);
      int r = seg1::querynxt(1, 1, n, x + 1, n);
      if (seg2::query(1, 1, n, l + 1, x) < r)
        cout << "1\n";
      else
        cout << "?\n";
    }
  }
}