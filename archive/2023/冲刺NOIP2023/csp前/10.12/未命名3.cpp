#include<bits/stdc++.h>
#define il inline
#define re register
#define ll long long
#define ull unsigned ll
#define uint unsigned int
#define umap unordered_map
#define uset unordered_set
#define mset multiset
#define IT iterator
#define pr pair
#define pq priority_queue
#define mpr make_pair
#define pii pr <int, int>
#define graph std :: vector <std :: pii>
#define checkmemory std :: cerr << (&m2 - &m1) / 1024.0 / 1024 << std :: endl;
#define int ll
bool m1;
const int N = 1e7 + 5, inf = 0x3f3f3f3f;
const double pi = acos(-1);
il int R () {
    int s = 0, f = 1; char ch = getchar();
    while (!isdigit(ch)) f = (ch == '-') ? -1 : 1, ch = getchar();
    while (isdigit(ch)) s = (s << 3) + (s << 1) + (ch ^ 48), ch = getchar(); 
    return s * f; 
}
int T, a[N], tot, vis[N], aa, bb, cc, dd, now, val1, val2, val3, val4, flag;
il void File () {
    freopen("array.in", "r", stdin);
    freopen("array.out", "w", stdout);
    return ;
}
il void init () {
    vis[1] = 1;
    for (int i = 2; i < N; i++) {
        if (!vis[i]) {
            a[++tot] = i;
        }
        for (int j = 1; j <= tot && 1ll * i * a[j] < N; j++) {
            vis[i * a[j]] = 1;
            if (i % a[j] == 0) break;
        }
    }
    return ;
}
bool m2;
signed main () {
//    File();
    // checkmemory;
    init();
    T = R();
    while (T--) {
        aa = R(), bb = R(), cc = R(), dd = R(), flag = 0;
        for (int i = 1; i <= tot && a[i] <= std :: max(dd, bb); i++) {
            val1 = val2 = val3 = val4 = 0, now = a[i];
            for (; now <= std :: max(dd, bb); now *= a[i]) val4 += dd / now, val3 += (cc - 1ll) / now, val2 += bb / now, val1 += (aa - 1) / now;
            if (val2 - val1 > val4 - val3) {
                flag = 1, puts("NE");
                break;
            }
        }
        if (!flag) puts("DA");
    }
    return 0;
}
