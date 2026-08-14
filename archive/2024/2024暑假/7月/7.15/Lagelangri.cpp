#include <bits/stdc++.h>
#define int long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
const int mod=998244353,N=2e3+55;;
int ksm(int a,int b){
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s%mod;
}
int x[N],y[N];
signed main() {
	//fil();
	int n=read(),k=read(),ans=0;
	for(int i=1;i<=n;i++) {
		x[i]=read(),y[i]=read();
	}
	for(int i=1;i<=n;i++) {
		int tmp=1;
		for(int j=1;j<=n;j++) {
			if(j==i) continue;
			tmp=tmp*(k-x[j]+mod)%mod;
			tmp=tmp*ksm(x[i]-x[j]+mod,mod-2)%mod;
		}
		ans=(ans+y[i]*tmp%mod)%mod;
	}
	cout<<ans%mod;
	return 0;
}

