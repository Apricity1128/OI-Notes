#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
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
const int N=1e5+100;
int a[N];
void work() {
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	sort(a+1,a+1+n);
	int mn=a[1];
	int tag=0,cnt=0;
	for(int i=1;i<=n;i++) {
		if(a[i]==mn) {
			cnt++;
		}
		if(a[i]%mn!=0) {
			tag=1;
		}
	} 
	if(cnt<=1||(cnt==2&&tag==1)) puts("YES");
	else puts("NO");
}
signed main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}

