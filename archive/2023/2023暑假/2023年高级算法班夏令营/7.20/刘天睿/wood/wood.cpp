#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e5+100;
ll read(){
	ll h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1ll)+(h<<3ll)+c-'0';
		c=getchar();
	}
	return h;
}
int main(){
//	freopen("ex_wood1.in","r",stdin);
//	freopen("wood.out","w",stdout);
int T;
cin>>T;
while(T--) {
	ll a=read(),b=read();
	ll c;
	if(a%2ll==1) c=(a-1ll)/2ll;
	else c=a/2ll;
	printf("%lld\n",max(0ll,b*(-1ll*c*c+(a-1)*c)));	
}
	return 0;
}

