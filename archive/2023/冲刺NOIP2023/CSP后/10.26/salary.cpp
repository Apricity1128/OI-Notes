#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read() {
    char c = getchar();
    int h = 0, tag = 1;
    while (c < '0' || c > '9') tag = (c == '-' ? -1 : 1), c = getchar();
    while (c >= '0' && c <= '9') h = (h << 1) + (h << 3) + (c ^ 48), c = getchar();
    return h * tag;
}
void fil() {
    freopen("salary.in", "r", stdin);
    freopen("salary.out", "w", stdout);
}
const int N = 5e5 + 100;
vector<int> s[N];
#define db long double
db f[N], p[N], val[N];
void dfs(int x, int fa) {
    f[x] = p[x];
    for (int i = 0; i < s[x].size(); i++) {
        int y = s[x][i];
        if (y == fa)
            continue;
        dfs(y, x);
        f[x] = f[x] * (1 - f[y]);
    }
}
struct mat {
    db s[3][3];  //
    mat(int x = 1) {
        memset(s, 0, sizeof s);
        for (int i = 0; i < 3; i++) s[i][i] = x;  //?
    }
    db *operator[](int x) { return s[x]; }
    vector<db> operator*(vector<db> y) {
        vector<db> z(3, 0);
        for (int k = 0; k < 3; k++)
            for (int i = 0; i < 3; i++) z[i] += s[i][k] * y[k];
        return z;
    }
    mat operator*(const mat b) const {
        mat c(0);
        for (int k = 0; k < 3; k++) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    c.s[i][j] += s[i][k] * b.s[k][j];
                }
            }
        }
        return c;
    }

} a[N];
void dfs1(int x, int fa) {
    for (int i = 0; i < s[x].size(); i++) {
        int y = s[x][i];
        db v = f[x] / (1.00 - f[y]);
        mat &m = a[y];
        m[0][0] = -v, m[0][1] = v, m[0][2] = 0, m[1][0] = 0, m[1][1] = 1, m[1][2] = 0;
        m[2][0] = -v * val[x], m[2][1] = v * val[x], m[2][2] = 1;
        m = a[x] * m;
        dfs1(y, 0);
    }
}
int main() {
//    fil();
    int n = read();
    for (int i = 1; i < n; i++) {
        int x = read();
        s[x].push_back(i + 1);
    }
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
    }
    for (int i = 1; i <= n; i++) {
        val[i] = read();
    }
    dfs(1, 0);
    dfs1(1, 0);
    db ans = 0;
    for (int i = 1; i <= n; i++) {
        vector<db> v = a[i] * vector<db>({ 1, 1, 0 });
        db sum = v[2];
        sum *= f[i];
        if (sum > 0)
            ans += sum;
    }
    printf("%.10Lf", ans);
    return 0;
}
