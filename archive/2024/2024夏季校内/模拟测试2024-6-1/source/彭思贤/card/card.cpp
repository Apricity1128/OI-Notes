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
ll n,A,B,C,a[N],b[N],c[N],ans,cnt,maxa,maxb;
int main(){
    freopen("card.in","r",stdin);
    freopen("card.out","w",stdout);
    read(n,A,B,C);
    for(int i=1;i<=n;i++){
    	read(a[i],b[i],c[i]);
    	maxa=max(maxa,a[i]);
    	maxb=max(maxb,b[i]);
    	if(i>=2&&c[i]!=c[i-1]){
    		cnt=1;
		}
	}
	for(ll i=A;i>=1;i--){
		for(ll j=B;j>=1;j--){
			ll sum=C,flag=0;
			for(int k=1;k<=n;k++){
				if(i<=a[k]&&j<=b[k]){
					flag=1;
					break;
				}
				if(i>a[k]&&j>b[k]){
					continue;
				}
				else{
					sum=min(sum,C-c[k]);
				}
			}
			if(flag==1){
				continue;
			}
			//cout<<i<<" "<<j<<" "<<sum<<endl;
			ans+=sum;
		}
	}
	write(ans);
	putchar('\n');
    fclose(stdin);
    fclose(stdout);
    return 0;
}
