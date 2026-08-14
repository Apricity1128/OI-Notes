#include <iostream>
using namespace std;
const int MAXN = 1e5 + 10;
int a[ MAXN ];
pair< int, int > st[ MAXN ][ 20 ];
int _lg[ MAXN ];
pair< int, int > query(int l, int r) {
    int t = _lg[ r - l + 1 ];
    return max(st[ l ][ t ], st[ r - (1 << t) + 1 ][ t ]);
}
pair< int, int > queryse(int l, int r, int p) {
    pair< int, int > res = { 0, 0 };

    if (p - 1 >= l) {
        res = max(res, query(l, p - 1));
    }

    if (p + 1 <= r) {
        res = max(res, query(p + 1, r));
    }

    return res;
}
int main() {
	freopen("stone.in","r",stdin);
	freopen("stone.out","w",stdout);
    int n, Q;
    cin >> n >> Q;

    for (int i = 2; i <= n; i++) {
        _lg[ i ] = _lg[ i / 2 ] + 1;
    }

    for (int i = 1; i <= n; i++) {
        cin >> a[ i ];
    }

    for (int i = 1; i <= n; i++) {
        st[ i ][ 0 ] = { a[ i ], i };
    }

    for (int j = 1; j <= 18; j++) {
        for (int i = 1; i + (1 << (j - 1)) <= n; i++) {
            st[ i ][ j ] = max(st[ i ][ j - 1 ], st[ i + (1 << (j - 1)) ][ j - 1 ]);
        }
    }

    while (Q--) {
        int p, k;
        cin >> p >> k;

        if (k == 1) {
            cout << 1 << "\n";
        } else {
            int res = 0;

            if (p + k <= n + 1) {
                pair< int, int > ma = query(p, p + k - 1),
                                 se = queryse(p, p + k - 1, ma.second);

                if (p + k == n + 1 or ma.first < a[ p + k ]) {
                    res += p + k - ma.second - 1;
                }

                if (se.second < ma.second and (p + k == n + 1 or se.first < a[ p + k ])) {
                    res++;
                }
            }

            if (p - k + 1 >= 1) {
                pair< int, int > ma = query(p - k + 1, p),
                                 se = queryse(p - k + 1, p, ma.second);

                if (p - k == 0 or ma.first < a[ p - k ]) {
                    res += ma.second - (p - k + 1);
                }

                if (se.second > ma.second and (p - k == 0 or se.first < a[ p - k ])) {
                    res++;
                }
            }

            cout << res << '\n';
        }
    }
}
