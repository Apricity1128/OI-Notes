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
const int N=5e5+500;
void work() {
	int n=read();
	for(int i=1;i<=n;i++) {
		int l=read(),r=read();a[i]=pii(l,r);
	}
	for(int i=1;i<=n;i++) {
				
	}
}
signed main(){
	//fil();
	int T=read();while(T--) work();	
	return 0;
}
