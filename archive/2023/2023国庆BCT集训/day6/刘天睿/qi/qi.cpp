#include <cstdio>
#include <cstring>
#include <iostream>
using namespace std;
#define ll long long
ll read(){
	char c=getchar();ll h=0;
	while(c<'0'||c>'9') c=getchar();
	while(c>='0'&&c<='9') h=(h<<1ll)+(h<<3ll)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("qi.in","r",stdin);
	freopen("qi.out","w",stdout);
}
ll tong[15][10];
int main(){
	//19198101918 11451411451 19198101918 11451411451 19198101918
	fil();
	ll t=read();
while(t--) {
	ll n=read();
	memset(tong,0,sizeof tong);
	for(int i=1;i<=n;i++) {
		ll x=read();
		int cnt=0;
		while(x) {
			tong[cnt][x%10ll]++;
			x=x/10ll;
			cnt++;
		}
	}
	ll ans=0;
	for(int i=13;i>=0;i--){
		ans*=10ll;
		for(int j=0;j<10;j++) {
			if(tong[i][j]>0&&(tong[i][j]-2)%3==0) {
				ans+=j;
			}
		}
	}
	printf("%lld\n",ans);
}
	return 0;
}

