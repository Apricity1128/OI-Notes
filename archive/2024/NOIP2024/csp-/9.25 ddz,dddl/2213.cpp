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
const int mod=998244353,N=1e5+5;
int ksm(int a,int b) {
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
} 
int fac[N],inv[N];
int binom(int a,int b) {
	return fac[a]*inv[b]%mod*inv[a-b]%mod;
}
void fil(){
	freopen("floor.in","r",stdin);
	freopen("floor.out","w",stdout);
}
signed main(){
	fil();
	int n=read(),m=read(),k=read();
	if(n>m) swap(n,m);
	fac[0]=1;
	for(int i=1;i<=1e5;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;
	if(n==1) {
		cout<<binom(n,m)<<endl;
	}
	else if(k==1) {
		cout<<1<<endl;
	}else if(k==2) {
		cout<<(n+m-2)%mod<<endl;
	}
	else if(k==3) {
		cout<<((n-1)*(n-2)%mod*ksm(2,mod-2)%mod+(m-1)%mod*(m-2)%mod*ksm(2,mod-2)%mod+(m-1)*(n-1)%mod*4%mod)%mod<<endl;
	}
	return 0;
}

