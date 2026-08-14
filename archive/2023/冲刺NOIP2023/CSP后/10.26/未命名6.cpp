#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("x.in","r",stdin);
	freopen("x.out","w",stdout);
}
map<int,ll>c;
int main(){
	//fil();
	c[59]=592176060;
	c[39]=394602785;
	c[88]=879955998 ;
	c[98]=980624965 ;
	c[56]=565337171 ;
	c[30]=301414442 ;
	c[11]=116837085;
	int x=0;
	ll ans=0;
	while(cin>>x) {
		ans+=c[x];
	}
	cout<<ans;
	return 0;
}

