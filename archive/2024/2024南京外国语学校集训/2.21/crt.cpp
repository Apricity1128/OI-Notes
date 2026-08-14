#include <bits/stdc++.h>
#define int __int128
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1e5+550;
void exgcd(int &x,int &y,int a,int b) {
	if(b==0) {
		x=1,y=0;
		return ;		
	}
	exgcd(x,y,b,a%b);int t=x;
	x=y;y=t-(a/b)*y;
}
int m[N],a[N];
signed main(){
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		m[i]=read(),a[i]=read();
	}
	for(int i=2;i<=n;i++) {
		int k1=0,k2=0;
		//m[i-1]k1+m[i]k2=gcd(m[i-1],m[i])
		exgcd(k1,k2,m[i-1],m[i]);
		//11k1+25k2=1
		int delta=(a[i]-a[i-1])/__gcd(m[i-1],m[i]); 
		k1=k1*delta;k2=-1*k2*delta;
		//k2通解：k2+n*m[i-1]
		k2=(k2%m[i-1]+m[i-1]+m[i-1]+m[i-1])%m[i-1];
		a[i]=m[i]*k2+a[i];m[i]=(m[i-1]/__gcd(m[i],m[i-1])*m[i]);
		a[i]%=m[i];
	}
	long long x=a[n]%m[n];
	cout<<x<<endl;
	return 0;
}

