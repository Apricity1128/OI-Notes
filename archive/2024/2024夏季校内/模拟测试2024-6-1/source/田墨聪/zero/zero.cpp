#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
#define ll long long
#define il inline
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') {f=-1;} c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
int main() {
	freopen("zero.in","r",stdin);
	freopen("zero.out","w",stdout);
	int n=read(),ans=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=2;j++) {
			int a=read();
			if(a==0) ans++;
		}
	}
	printf("%d\n",ans);
	return 0;
}

