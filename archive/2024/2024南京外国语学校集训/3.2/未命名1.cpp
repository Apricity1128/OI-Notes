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
const int N=3e5+5;
int a[N],b[N],sa[N],sb[N];
void work() {
	int n=read(),q=read(),ta=0,tb=0;
	for(int i=1;i<=n;i++) a[i]=read(),sa[i]=sa[i-1]+a[i],ta+=a[i];
	for(int i=1;i<=n;i++) b[i]=read(),sb[i]=sb[i-1]+b[i],tb+=b[i];
	for(int i=1;i<=q;i++) {
		int l=read(),r=read();
		int x1=sa[r]-sa[l-1],x2-ta-x1;
		int k1=sb[r]-sb[l-1],k2=tb-k1;
		int k=k1-k2,t=x2-x1;
		if(k<t) {
			
		}
	}
} 
int main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}

