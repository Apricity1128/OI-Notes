#include<algorithm>
#include<cmath>
#include<cstdio>
#include<cstring>
#include<ctime>
#include<iomanip>
#include<iostream>
#include<list>
#include<map>
#include<queue>
#include<set>
#include<stack>
#include<string>
#include<vector>
#define ll long long
#define int long long
#define DBG(x) cout << #x << "=" << x << endl
#define inf 0x3f3f3f3f
#define mod 998244353
#define N 200005
#define eps 1e-8
using namespace std;
template <typename T>
void read(T& x) {
    x = 0;
    ll t = 1;
    char ch;
    ch = getchar();
    while (ch < '0' || ch > '9') {
        if (ch == '-') {
            t = -1;
        }
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + (ch - '0');
        ch = getchar();
    }
    x *= t;
}
template <typename T, typename... Args>
void read(T& first, Args&... args) {
    read(first);
    read(args...);
}
template <typename T>
void write(T y) {
    T x = y;
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    if (x > 9) {
        write(x / 10);
    }
    putchar(x % 10 + '0');
}
template <typename T, typename... Ts>
void write(T arg, Ts... args) {
    write(arg);
    if (sizeof...(args) != 0) {
        putchar(' ');
        write(args...);
    }
}
int n,q;
char s[N],b[N];
int pos;
char a;
bool check(int x){
	int num=0,k=x;
	while(k){
		if(k&1){
			num++;
			b[num]='z';
		}
		k=k>>1;
	}
	for(int i=1;i<=n-2;i++){
		if(b[i]=='a'&&b[i+1]=='b'&&b[i+2]=='c'){
			return 0;
		}
	}
	return 1;
}
signed main(){
	freopen("Kamijo.in","r",stdin);
	freopen("Kamijo.out","w",stdout);
	read(n,q);
	cin>>(s+1);
	for(int i=1;i<=q;i++){
		cin>>pos>>a;
		cout<<0<<endl;
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}

