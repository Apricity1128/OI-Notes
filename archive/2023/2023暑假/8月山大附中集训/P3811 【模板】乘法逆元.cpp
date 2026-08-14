#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=3e6+5;
int mod;
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c^48,c=getchar();
	return h;
}
int n,p;
int ksm(int a,int b){
	if(b==1) return a%p;
	int s=ksm(a,b/2)%p;
	s=s*s%p;
	if(b%2==1) s=s*a%p;
	return s%p;
}
int c[N],b[N];
signed main(){
	n=read(),p=read();
	c[0]=1;
	for(int i=1;i<=n;i++) {
		c[i]=(c[i-1]*i)%p;
		cout<<c[i]<<" ";
	}
	return 0;
	int d=ksm(c[n],p-2)%p;
	cout<<c[n]<<endl;
	for(int i=n;i>=1;i--) {
		b[i]=(d*c[i-1]%p);
//		cout<<b[i]<<endl;
		d=d*i%p;
	}
	for(int i=1;i<=n;i++) {
		printf("%lld\n",b[i]%p);
	}
	return 0;
}
