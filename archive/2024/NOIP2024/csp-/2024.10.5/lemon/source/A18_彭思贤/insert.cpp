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
#define DBG(x) cout << #x << "=" << x << endl
#define inf 0x3f3f3f3f
#define mod 998244353
#define N 5000005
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
int n,m,A,a[N],b[N*2],vis1[N],vis2[N*2];
ll visl[N],visr[N];
deque<int> q;
signed main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	read(n,m,A);
	for(int i=1;i<=n;i++){
		read(a[i]);
		b[i*2]=a[i];
		b[i*2-1]=A;
	}
	b[2*n+1]=A;
//	for(int i=1;i<=2*n+1;i++){
//		cout<<b[i]<<" ";
//	}
	q.push_back(1);
	for(int i=2;i<=m;i++){
		while(!q.empty()&&a[i]>a[q.back()]){
			q.pop_back();
		}
		q.push_back(i);
	}
	vis1[1]=a[q.front()];
	for(int l=2,r=m+1;r<=n;l++,r++){
		while(!q.empty()&&a[r]>a[q.back()]){
			q.pop_back();
		}
		q.push_back(r);
		while(!q.empty()&&q.front()<l){
			q.pop_front();
		}
		vis1[l]=a[q.front()];
	}
	//***************************************************
	q.clear();
	q.push_back(1);
	for(int i=2;i<=m*2-1;i++){
		while(!q.empty()&&b[i]>b[q.back()]){
			q.pop_back();
		}
		q.push_back(i);
	}
	vis2[1]=b[q.front()];
	for(int l=2,r=m*2;r<=2*n+1;l++,r++){
		while(!q.empty()&&b[r]>b[q.back()]){
			q.pop_back();
		}
		q.push_back(r);
		while(!q.empty()&&q.front()<l){
			q.pop_front();
		}
		vis2[l]=b[q.front()];
	}
	ll ans=0;
	for(int i=n-m+1;i>=1;i--){
		visr[i]=vis1[i]+visr[i+1];
	}
	for(int i=m;i<=n;i++){
		visl[i]=visl[i-1]+vis1[i-m+1];
	}
	//cout<<endl;
	for(int i=1;i<=2*n-2*m+3;i+=2){
		b[(i+1)/2-1]=vis2[i];
	}
//	for(int i=1;i<=n-m+1;i++){
//		cout<<visl[i+m-1]<<" "<<visr[i]<<endl;
//	}
//	for(int i=0;i<=n-m+1;i++){
//		cout<<b[i]<<endl;
//	}
	ll sum=0;
	for(int i=0;i<=m-2&&i<=n-m+1;i++){
		sum=sum+b[i];
		ans=max(ans,sum+visr[i+1]);
		//cout<<"&&&"<<sum+visr[i+1]<<endl;
	}
	for(int l=0,r=m-1;r<=n-m+1;l++,r++){
		sum=sum+b[r]-b[l-1];
		//cout<<"***"<<sum+visr[r+1]+visl[r]<<endl;
		ans=max(ans,sum+visr[r+1]+visl[r]);
	}
	sum=0;
	for(int i=n-m+1;i>=n-m+1-m+2&&i>=0;i--){
		sum=sum+b[i];
		ans=max(ans,sum+visl[i+m-1]);
	}
	cout<<ans<<endl;
//	cout<<endl;
	fclose(stdin);
	fclose(stdout);
	return 0;
}

