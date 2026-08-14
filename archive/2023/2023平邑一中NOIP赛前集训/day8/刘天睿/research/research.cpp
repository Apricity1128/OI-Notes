#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("research.in","r",stdin);
	freopen("research.out","w",stdout);
}
int n,m,mod;
const int N=2e5+100;
int ksm(int a,int b){
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s;
}
int a[N];
void work1(){
	for(int i=1;i<=m;i++) {
		int op=read();
		if(op==1) {
			int	l=read(),r=read(),x=read();
			for(int j=l;j<=r;j++) {
				a[j]=ksm(x,a[j])%mod;
			}
		}else{
			int l=read(),r=read();
			int sum=0;
			for(int j=l;j<=r;j++) {
				sum=(sum+a[j])%mod;//a[j];
			}
			printf("%lld\n",sum);
		}
	}
}
signed main(){
	fil();
	n=read(),m=read(),mod=read();
	for(int i=1;i<=n;i++) a[i]=read()%mod;
	if(n<=2000) {
		work1();
	}
	return 0;
}

