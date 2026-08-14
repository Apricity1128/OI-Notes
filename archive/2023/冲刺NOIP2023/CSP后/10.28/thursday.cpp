#include <bits/stdc++.h>
#define int long long
#define db if (0)
using namespace std;
int read() {
    char c = getchar();
    int h = 0, tag = 1;
    while (c < '0' || c > '9') tag = (c == '-' ? -1 : 1), c = getchar();
    while (c >= '0' && c <= '9') h = (h << 1) + (h << 3) + (c ^ 48), c = getchar();
    return h * tag;
}
void fil() {
    freopen("thursday.in", "r", stdin);
    freopen("thursday.out", "w", stdout);
}
const int N = 1e5 + 100;
int a[N], b[N], c[N];
int n, m, q;
const int SN = 410;
struct FK1 {
    // O(1) 区间和，O(sqrt) 单点修改
    int sn, num, blk[N], lft[SN], qz1[SN], qz2[SN][N];
    void init() {
        sn = sqrt(n + 1), num = (n + sn - 1) / sn;
        db cout << sn << "! " << num << endl;
        for (int i = 1; i <= n; i++) blk[i] = (i - 1) / sn + 1;
        for (int i = 1; i <= num; i++) lft[i] = (i - 1) * sn + 1;
        lft[num + 1] = n + 1;
    }
    void add(int x, int y) {
        for (int i = blk[x]; i <= num; i++) {
            qz1[i] += y;
        }
        for (int i = x; i <= lft[blk[x] + 1] - 1; i++) {
            db if (x == 2) cout << i << "wxx\n";
            qz2[blk[x]][i] += y;
        }
    }
#define R(x) (lft[blk[x] + 1] - 1)
    int query(int l, int r) {
        int x = blk[l], y = blk[r];
        if (blk[l] == blk[r]) {
            return qz2[x][r] - qz2[x][l - 1];
        }
        if (x == y - 1) {
            return qz2[y][r] + qz2[x][R(l)] - qz2[x][l - 1];
        }
        db cout << "lyb" << x << " " << R(l) << endl;
        int sum1 = qz2[x][R(l)] - qz2[x][l - 1];
        int sum2 = qz1[y - 1] - qz1[x];
        int sum3 = qz2[y][r];
        db cout << sum1 << " " << sum2 << " " << sum3 << endl;
        return sum1 + sum2 + sum3;
    }
} fk;
int blk[N], lft[SN];
int sm, num;
int cnt[SN][N], val[SN];
void init() {
    sm = sqrt(m);
    num = (m + sm - 1) / sm;
    for (int i = 1; i <= m; i++) blk[i] = (i - 1) / sm + 1;
    for (int i = 1; i <= num; i++) {
        lft[i] = (i - 1) * sm + 1;
    }
    lft[num + 1] = m + 1;
}
#define L(x) (lft[blk[x]])
#define R(x) (lft[blk[x] + 1] - 1)
signed main() {
    fil();
    n = read(), m = read(), q = read();
    fk.init();
    init();
    for (int i = 1; i <= n; i++) {
        a[i] = read();
        fk.add(i, a[i]);
    }
    //	fk.add(2,7);
    db cout << "!!!" << fk.query(1, 5) << endl;
    //	return 0;
    for (int i = 1; i <= m; i++) {
        b[i] = read(), c[i] = read();
        cnt[blk[i]][b[i]]++, cnt[blk[i]][c[i] + 1]--;
    }
    for (int i = 1; i <= num; i++) {
        for (int j = 1; j <= n; j++) {
            cnt[i][j] += cnt[i][j - 1];
            val[i] += cnt[i][j] * a[j];
        }
    }
    for (int i = 1; i <= q; i++) {
        int op = read();
        if (op == 1) {
            int x = read(), y = read();
            int delta = y - a[x];
            for (int j = 1; j <= num; j++) {
                val[j] += cnt[j][x] * delta;
            }
            a[x] = y;
            fk.add(x, delta);
        } else {
            int l = read(), r = read();
            int ans = 0;
            if (blk[l] == blk[r]) {
                for (int j = l; j <= r; j++) {
                    ans += (fk.query(b[j], c[j]));
                }
            } else {
                for (int j = l; j <= R(l); j++) ans += fk.query(b[j], c[j]);
                for (int j = blk[l] + 1; j <= blk[r] - 1; j++) ans += val[j];
                for (int j = L(r); j <= r; j++) ans += fk.query(b[j], c[j]);
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}
