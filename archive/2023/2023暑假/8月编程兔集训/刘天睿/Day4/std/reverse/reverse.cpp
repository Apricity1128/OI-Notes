#include <cstdio>
#include <cctype>
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <queue>
#include <set>
#include <map>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
#define std

const int N = 1000005;

int n, t;
typedef long long ll;

inline void read(int &x) {
	register char ch = 0; register bool w = 0;
	for(x = 0; !std::isdigit(ch); w |= ch == '-', ch = getchar());
	for(; std::isdigit(ch); x = x * 10 + ch - '0', ch = getchar());
	(w) && (x = -x);
	return;
}

char str[N], res[N];
int k, opr[N];
struct node {
    int l, r, num, rev;
} nd[N], tr[N];

int main() {
#ifndef std
    int opt; read(opt);
    
    freopen("reverse10.in", "w", stdout);
    srand(time(0));
    auto gens = [&]() {
        int rd = rand() % 26;
        return (char)(rd + 'a');
    };
    auto genb = [&]() {
        int rd = rand() % 26;
        return (char)(rd + 'A');
    };
    for(int i = 1; i <= n; ++i) {
        int rd = rand() % 2;
        if(rd) printf("%c", gens());
        else printf("%c", genb());
    }
    printf("\n%d\n", k);
    static int p[N];
    for(int i = 1; i <= n; ++i) {
        p[i] = i;
    }
    std::random_shuffle(p + 1, p + n + 1);
    if(opt == 0) {
        std::sort(p + 1, p + k + 1);
        for(int i = 1; i <= k; ++i) printf("%d ", p[i]);
    } else {
        for(int i = 1; i <= k; ++i) printf("%d ", i);
    }
    printf("\n");
    fclose(stdout);
    freopen("reverse10.in", "r", stdin);
    freopen("reverse10.ans", "w", stdout);
#endif
	freopen("reverse.in","r",stdin);
	freopen("reverse.out","w",stdout);
    scanf("%s", str + 1);
    n = strlen(str + 1);
    read(k);
    for(int i = 1; i <= k; ++i) read(opr[i]);
    int cnt = 0;
    for(int i = 1; i <= k; ++i) {
        nd[++cnt].l = opr[i - 1] + 1, nd[cnt].r = opr[i], nd[cnt].num = cnt;
    }
    int nowl = 1, nowr = cnt, now = 1;
    for(int i = cnt; i >= 1; --i) {
        if(now & 1) tr[nowl] = nd[i], tr[nowl].rev = now, ++nowl;
        else tr[nowr] = nd[i], tr[nowr].rev = now, --nowr;
        now ^= 1;
    }
    int p1 = 0;
    for(int i = 1; i <= cnt; ++i) {
        // printf("%d %d %d %d %d\n", i, tr[i].num, tr[i].l, tr[i].r, tr[i].rev);
        if(tr[i].rev) {
            for(int j = tr[i].r; j >= tr[i].l; --j) res[++p1] = str[j];
        } else {
            for(int j = tr[i].l; j <= tr[i].r; ++j) res[++p1] = str[j];
        }
    }
    for(int i = opr[k] + 1; i <= n; ++i) res[++p1] = str[i];
    printf("%s\n", res + 1);
    return 0;
}
