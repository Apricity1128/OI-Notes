# include <bits/stdc++.h>
using namespace std;
namespace Base{
    # define mr make_pair 
    typedef long long ll; 
    typedef double db;
    const int inf = 0x3f3f3f3f, INF = 0x7fffffff;
    const ll  infll = 0x3f3f3f3f3f3f3f3fll, INFll = 0x7fffffffffffffffll;
    template<typename T> void read(T &x){
        x = 0; int fh = 1; double num = 1.0; char ch = getchar();
        while (!isdigit(ch)){ if (ch == '-') fh = -1; ch = getchar(); }
        while (isdigit(ch)){ x = x * 10 + ch - '0'; ch = getchar(); }
        if (ch == '.'){
            ch = getchar();
            while (isdigit(ch)){num /= 10; x = x + num * (ch - '0'); ch = getchar();}
        }
        x = x * fh;
    }
    template<typename T> void chmax(T &x, T y){x = x < y ? y : x;}
    template<typename T> void chmin(T &x, T y){x = x > y ? y : x;}
}
using namespace Base;

const int N = 1000010;
int id, n, num[3][N];
int main(){
    srand((int)time(0));
    read(id);
    read(n);
    printf("%d\n", n);
    if (id >= 7 && id <= 9){
        for (int i = 1; i <= 2; i++){
            for (int j = 1; j <= n; j++)
                printf("%d%c", rand() % 3 - 1, (j == n) ? '\n' : ' ');
        }
        return 0;
    }
    // fourth parts: first 100, second 1e7, third 5, fourth 1000
    int p1 = n / 5, p2 = n / 5 * 2, p3 = n / 5, p4 = n - p1 - p2 - p3;
    for (int i = 1; i <= 2; i++){
        for (int j = 1; j <= p1; j++) num[i][j] = rand() % 100 - 50;
        for (int j = 1; j <= p2; j++) num[i][j + p1] = rand() % 10000000 - 5000000;
        for (int j = 1; j <= p3; j++) num[i][j + p1 + p2] = rand() % 10 - 5;
        for (int j = 1; j <= p4; j++) num[i][j + p1 + p2 + p3] = rand() % 1000 - 500;
    }
    if (id >= 10 && id <= 12){
        int t = 0;
        while (t <= n){
            int k = rand() % 10 + 1;
            t += k;
            if (t > n) break;
            num[1][t] = 0;
        }
        t = 0;
        while (t <= n){
            int k = rand() % 10 + 1;
            t += k;
            if (t > n) break;
            num[2][t] = 0;
        }
    }
    for (int i = 1; i <= 2; i++)
        for (int j = 1; j <= n; j++)
            printf("%d%c", num[i][j], (j == n) ? '\n' : ' ');
    return 0;
}