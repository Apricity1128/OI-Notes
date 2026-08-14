#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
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
signed main(){
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) t[i].a=read();
	for(int i=1;i<=n;i++) t[i].b=read();
	for(int i=1;i<=n;i++) t[i].c=read();
	
	for(int i=1;i<=n;i++) {
		
	}
	return 0;
}
