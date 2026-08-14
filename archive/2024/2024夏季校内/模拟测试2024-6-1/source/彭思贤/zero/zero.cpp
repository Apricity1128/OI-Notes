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
#define rank rk
#define DBG(x) cout << #x << "=" << x << endl
#define inf 0x3f3f3f3f
#define mod 10007
#define N 700005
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
int n,a[N][5],flag=0,cnt=0;
int main(){
    freopen("zero.in","r",stdin);
    freopen("zero.out","w",stdout);
    read(n);
    for(int i=1;i<=2;i++){
    	for(int j=1;j<=n;j++){
    		read(a[i][j]);
    		if(a[i][j]>1){
    			flag=1;
			}
			if(a[i][j]==0){
				cnt++;
			}
		}
	}
	if(flag==1){
		cout<<0<<endl;
	}
	else{
		cout<<cnt<<endl;
	}
    fclose(stdin);
    fclose(stdout);
    return 0;
}
