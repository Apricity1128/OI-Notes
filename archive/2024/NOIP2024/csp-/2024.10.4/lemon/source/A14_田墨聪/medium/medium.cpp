#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
using namespace std;
#define ll long long
#define il inline
#define N 500005
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
int n,k,a[N];
il void mian() {
	n=read(),k=read();
	for(int i=1;i<=n;i++) a[i]=read();
	if(k!=1) {printf("0\n");return;}
	sort(a+1,a+n+1);
	printf("%d\n",a[(n+1)/2]);
}
int main() {
	freopen("medium.in","r",stdin);
	freopen("medium.out","w",stdout);
	int t=read();
	while(t--) {
		mian();
	}
	return 0;
}

