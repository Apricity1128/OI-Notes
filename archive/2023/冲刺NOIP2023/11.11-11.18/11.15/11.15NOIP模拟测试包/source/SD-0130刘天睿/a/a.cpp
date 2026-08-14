#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
const int N=100;
int a[N],b[N];
signed main(){
	fil();
	int n=read(),s=read(),m=read(),k=read();
	int xj=0;
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) b[i]=a[i];
	for(int i=1;i<=k;i++) {
		swap(a[s],a[m]);
		for(int j=1;j<n;j++) {
			swap(a[j],a[j+1]);
		}
		int tag=0;
		for(int j=1;j<=n;j++) {
			if(a[j]!=b[j]) {
				tag=1;
				break;
			}
		}
		if(tag==0) {
			xj=i;
			break;
		}
		if(i==k) {
			for(int j=1;j<=n;j++) {
				printf("%lld ",a[j]);
			}	
			return 0;
		}
	}
	k%=xj;
	for(int i=1;i<=k;i++) {
		swap(a[s],a[m]);
		for(int j=1;j<n;j++) {
			swap(a[j],a[j+1]);
		}
		int tag=0;
		for(int j=1;j<=n;j++) {
			if(a[j]!=b[j]) {
				tag=1;
				break;
			}
		}
	}
	for(int i=1;i<=n;i++) {
		printf("%lld ",a[i]);
	}
}
