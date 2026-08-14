#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("aminusb.in","r",stdin);
	freopen("aminusb.out","w",stdout);
}
signed main(){
	//fil();
		freopen("aminusb.out","w",stdout);
	int res=1;
	for(int i=1;i<=21;i++) {
		res*=i;
		cout<<i<<" "<<res<<endl;
	}
	return 0;
}

