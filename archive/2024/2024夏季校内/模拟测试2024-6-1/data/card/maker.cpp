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

int id, n, MAXN;
int main(){
    srand((int)time(0));
    read(id);
    read(n); read(MAXN); 
    int A = MAXN / 2 + rand() % (MAXN / 2 + 1), B = MAXN / 2 + rand() % (MAXN / 2 + 1), C = MAXN / 2 + rand() % (MAXN / 2 + 1);
    printf("%d %d %d %d\n", n, A, B, C);
    int fix = rand() % C + 1;
    for (int i = 1; i <= n; i++){
        if (id <= 12 && id >= 9)
            printf("%d %d %d\n", rand() % A + 1, rand() % B + 1, fix);
            else printf("%d %d %d\n", rand() % A + 1, rand() % B + 1, rand() % C + 1);
    }
    return 0;
}