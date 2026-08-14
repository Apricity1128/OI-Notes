#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
#define int long long
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:tag),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h*tag;
}
int n,m;
int a[N],sum[N]; 
void fil(){
	freopen("sun.in","r",stdin);
	freopen("sun.out","w",stdout);
}
signed main(){
	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read(),sum[i]=sum[i-1]+a[i];
	int s=0,maxx=-0x3f3f3f3f3f,k=0;
	for(int i=1;i<=n;i++) {
		s+=sum[i];
		if(s<0) {
			if(maxx<0) {
				cout<<-1;
				return 0;
			}
			
			k+= (-s/maxx);
			s+= (-s/maxx)*maxx;
			if(s<0) {
				s+=maxx;
				k++;
			}
		}
		maxx=max(maxx,sum[i]);
	}
	cout<<n+k;
	return 0;
}
