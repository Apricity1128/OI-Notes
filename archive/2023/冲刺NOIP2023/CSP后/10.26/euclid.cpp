#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("euclid.in","r",stdin);
	freopen("euclid.out","w",stdout);
}
signed main(){
	fil();
	int T=read();
	for(int i=1;i<=T;i++) {
		int g=read(),h=read();
		int res=1,b;
		for(int j=1;j<=20;j++){
			//4 2
			res=res*h;
			if(res>g) {
				b=ceil((1.0*res)/(1.0*g))*g;
				break;
			}
		}		
		printf("%lld %lld\n",b,b*h+g);
	}		
	return 0;
}

