#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll read(){
	char c=getchar();ll h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1ll)+(h<<3ll)+c-'0',c=getchar();
	return h;
}
const int N=2e5+100;
ll a[N],s[N];
void fil(){
	freopen("mid.in","r",stdin);
	freopen("mid.out","w",stdout);
}
int main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	sort(a+1,a+1+n);
	for(int i=1;i<=n;i++) {
		s[i]=s[i-1]+a[i];
	}	
	int k=read();
	for(int i=1;i<=k;i++) {
		ll p=read();
		int x=lower_bound(a+1,a+1+n,p)-(a);
		printf("%lld\n",s[n]-s[x-1]-p*(n-x+1));
	}
	
	return 0;
}
