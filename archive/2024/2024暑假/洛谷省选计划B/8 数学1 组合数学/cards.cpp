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
const int N=5005,mod=998244353;
int brace[N][N];
int fac[N],inv[N];
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
int binom(int n,int m) {
	if(m<0||n<m) return 0;
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
int calc(int n,int m) {
	int res=1;
	for(int i=n;i>=n-m+1;i--) res=res*i%mod;
	return res;
}
int underpow[N],ppow[N];
signed main(){
//	fil();
	int n=read(),m=read(),k=read();
	brace[0][0]=1;
	for(int i=1;i<=k;i++) {
		for(int j=1;j<=i;j++) {
			brace[i][j]=(j*brace[i-1][j]%mod+brace[i-1][j-1])%mod;
		} 
	}
	underpow[0]=n;
	for(int i=1;i<=k;i++) underpow[i]=underpow[i-1]*(n-i)%mod;
	inv[0]=1,fac[0]=1;
	for(int i=1;i<=N-100;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;	
	int res=ksm(ksm(m,n)%mod,mod-2)%mod;
	ppow[0]=ksm(m,n)%mod;
	for(int i=1;i<=k;i++) ppow[i]=ppow[i-1]*ksm(m,mod-2)%mod;
	int sum=0;
	for(int j=0;j<=k;j++) {
		sum+=brace[k][j]*calc(n,j)%mod*ppow[j]%mod;
		sum%=mod;
	}
//	cout<<res<<" "<<sum<<endl;
	cout<<(res*sum%mod)<<endl;
	return 0;
}

