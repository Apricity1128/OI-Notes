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
const int N=2050;
int f[N][N],sum[N];const int mod=1e9+9;
int a[N],b[N];
int ksm(int a,int b) {
	a=a%mod;
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int sgn(int x) {
	if(x%2==1) return mod-1;
	else return 1;
}
int inv[N],fac[N],g[N];
int binom(int a,int b) {
	return fac[a]*inv[b]%mod*inv[a-b]%mod;
}
signed main(){
//	fil();
	int n=read(),k=read();
	inv[0]=fac[0]=1;
	for(int i=1;i<=500*4;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) b[i]=read();
	sort(a+1,a+1+n);sort(b+1,b+1+n);
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			if(b[j]<a[i]) sum[i]++;
		}
	}
	f[0][0]=1;
	for(int i=1;i<=n;i++) {
		for(int j=0;j<=i;j++) {
			f[i][j]=f[i-1][j];
			if(j>=1) f[i][j]+=f[i-1][j-1]*(sum[i]-j+1)%mod;
			f[i][j]%=mod;				
		}
	}
	int ans=0;
	k=(n+k)/2; 
	for(int i=0;i<=n;i++) {
		g[i]=(f[n][i]*fac[n-i]%mod);
//		cout<<i<<" "<<g[i]<<endl;
	}
	for(int i=k;i<=n;i++) {
//		cout<<i<<" "<<sgn(i-k)<<" "<<(sgn(i-k)*binom(i,k)%mod*g[i]%mod)<<endl;
		ans=(ans+(sgn(i-k)*binom(i,k)%mod*g[i]%mod)%mod)%mod;
	}
	cout<<ans;
	return 0;
}
/*
4 2
5 35 15 45
40 20 10 30

*/

