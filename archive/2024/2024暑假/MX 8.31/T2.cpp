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
const int mod=998244353,N=2e3+5;
int ksm(int a,int b) {
	if(b==0) return 1;
	a%=mod;
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s; 
} 
int inv[N],fac[N];
int binom(int a,int b) {
	return fac[a]*inv[b]%mod*inv[a-b]%mod;
}
int sgn(int x) {
	if(x%2==1) return mod-1;
	else return 1;
}
signed main(){
//	fil();
	int n=read(),k=read();
	int tot=0;
	inv[0]=fac[0]=1;
	for(int i=1;i<=1100;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;
	for(int i=1;i<=k;i++) {
		int sum=0;
		for(int j=i;j<=k;j++) {
//			for(int t=j;t<=k;t++) 
				sum+=binom(k,j)%mod*sgn(j-i)%mod*ksm(n-1,k-j)%mod,			sum%=mod;
		}
		tot+=sum*n%mod*i%mod;
		tot%=mod;
	}
	cout<<tot<<"\n";
	return 0;
}

