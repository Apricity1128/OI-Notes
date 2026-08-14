#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
#define int long long
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
int n,m;
int a[N];
int main(){
	n=read();
	int maxx=-1,minn=0x3f3f3f3f
	for(int i=1;i<=n;i++) {
		a[i]=read();
		maxx=max(maxx,a[i]+a[i-1]);
		minn=min(minn,a[i]);
	}
	cout<<maxx-minn<<endl;
	return 0;
}

