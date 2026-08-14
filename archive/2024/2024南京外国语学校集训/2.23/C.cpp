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
const int N=5e5+5;

int c[N],s[N],t[N];
void work() {
	int n=read(),q=read();
	for(int i=1;i<=n;i++) c[i]=read();
	for(int i=1;i<=n;i++) {
		if(c[i]>1) t[i]=c[i]-1,s[i]=s[i-1]-t[i];
		else {
			t[i]=1;s[i]=s[i-1]+t[i];
		}
	}
	for(int i=1;i<=q;i++) {
		int l=read(),r=read();
		if(s[r]-s[l-1]<=0&&r>l) {
			puts("YES");
		}else{
			puts("NO");
		}
	} 
}
signed main(){
	//fil();
	int t=read();
	while(t--) {
		work();
	}
	return 0;
}

