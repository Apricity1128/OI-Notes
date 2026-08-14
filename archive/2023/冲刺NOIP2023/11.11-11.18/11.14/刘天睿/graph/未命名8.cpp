#include <bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=(c=='-'?-1:1);
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("idk.in","r",stdin);
	freopen("idk.out","w",stdout);
}
#define int long long
int minx,miny,maxx,maxy;
signed main() {
	int n=read();
	minx=miny=1e9;
	for(int i=1;i<=n;i++) {
		int x=read(),y=read();
		minx=min(minx,x),maxx=max(maxx,x);
		miny=min(miny,y),maxy=max(maxy,y);
	}
	cout<<(maxx-minx)*(maxy-miny);
	return 0;
}

