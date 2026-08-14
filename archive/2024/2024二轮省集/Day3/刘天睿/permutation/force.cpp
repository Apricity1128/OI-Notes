#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("permutation01.in","r",stdin);
	freopen("baoli.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
signed main() {
	fil();
	int T=read();
	for(int i=1;i<=T;i++) {
		int a=read(),b=read(),c=read(),d=read();
		int sum=1,sum2=1;
		for(int j=a;j<=b;j++) sum*=j;
		for(int j=c;j<=d;j++) sum2*=j;
		if(sum2%sum==0) {
		puts("YES");		}else{
			puts("NO");
		}
	}
	return 0;
}

