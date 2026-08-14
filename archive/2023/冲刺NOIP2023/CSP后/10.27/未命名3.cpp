#include <cstdio>

#include <list>

using namespace std;

const int N = 2010;

int n;
char s[N][N];

char swp(char c) {
    return c == 'R' ? 'B' : 'R';
}

int main() {
    scanf("%d", &n);

    for (int i = 2; i <= n; ++i) {
        scanf("%s", s[i] + 1);

        for (int j = 1; j < i; ++j)
            s[j][i] = s[i][j];
    }

    for (int i = 1; i <= n; ++i) {
        list<int> lst;
        lst.push_back(i);
        list<int>::iterator p = lst.begin();
        char fr;

        for (int j = 1; j <= n; ++j)
            if (i != j) {
                if (lst.size() == 1) {
                    lst.push_back(j);
                } else {
                    if (s[j][*p] == fr) {
                        lst.insert(++p, j);
							
                        if (p == lst.end() || s[*p][j] != fr)
                            --p;
                    } else {
                        lst.insert(p, j);
                        --p;

                        if (p != lst.begin() && s[*prev(p)][j] != fr)
                            --p;
                    }
                }

                if (p == lst.begin()) {
                    p = lst.end();
                    --p;
                }

                fr = s[i][*next(lst.begin())];
            }

        printf("%d\n", n);

        for (int x : lst)
            printf("%d ", x);

        putchar('\n');
    }

    return 0;
}
