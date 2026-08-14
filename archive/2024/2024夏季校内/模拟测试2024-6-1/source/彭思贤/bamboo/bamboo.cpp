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
#define N 100005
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
ll n,m,h[150],maxx,sum;
int main(){
    freopen("bamboo.in","r",stdin);
    freopen("bamboo.out","w",stdout);
    read(n,m);
    for(int i=1;i<=n;i++){
    	read(h[i]);
    	maxx=max(maxx,h[i]);
	}
	if(m==1){
		putchar('1');
		putchar('\n');
		return 0;
	}
	for(int i=1;i<=n;i++){
		sum+=maxx-h[i];	
	}
//	cout<<maxx<<endl;
//	cout<<sum<<endl;
	if(sum<m){
		maxx+=(m-sum)/n;
		write(maxx);
		putchar('\n');
	}
	else{
		for(ll i=maxx;i>=1;i--){
			sum=0;
			for(int j=1;j<=n;j++){
				if(h[j]%i==0){
					continue;
				}
				sum+=i*(h[j]/i+1)-h[j];
			}
			if(sum<m){
				write(i);
				putchar('\n');
				break;
			}
		}
	}
    fclose(stdin);
    fclose(stdout);
    return 0;
}
