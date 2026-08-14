#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
const int N=1e5+100;
int a[N]; 
int main() {
	int n=read();
	int x=0;
	for(int i=1;i<=n;i++) a[i]=read(),x=__gcd(x,a[i]);
	cout<<x<<endl;
	return 0;
}

