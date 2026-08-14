#include <bits/stdc++.h>
using namespace std;
const int N=1e6+100;
void fil(){
	freopen("divide.in","r",stdin);
	freopen("divide.out","w",stdout);
}
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
#define ll long long
ll f[N],a[N],m[N];
int n,q;
int main(){
//	fil();
	n=read();
	q=read();
	ll maxx=0;
	memset(f,0x3f,sizeof f);
	for(int i=1;i<=n;i++) a[i]=read(),f[i]=a[i];
	for(int i=1;i<=q;i++) m[i]=read(),maxx=max(maxx,m[i]);
	for(int i=n+1;i<=maxx;i++) {
		for(int j=1;j<=n;j++) {
			f[i]=min(f[i],f[j]+f[i-j]);
		}
//		cout<<f[i]<<"\n"; 
	}
	
	for(int i=1;i<=q;i++) {
		printf("%lld\n",f[m[i]]);
	}
	return 0;
}

