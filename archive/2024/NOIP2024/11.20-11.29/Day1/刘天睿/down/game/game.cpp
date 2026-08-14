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
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
}
int n;
void work() {
	
}
signed main(){
	//fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) b[i]=read();
	int m=read();
	for(int i=1;i<=m;i++) {
		int x=read(),k=read();
		a[x]=k;
		work();
	}
	return 0;
}
