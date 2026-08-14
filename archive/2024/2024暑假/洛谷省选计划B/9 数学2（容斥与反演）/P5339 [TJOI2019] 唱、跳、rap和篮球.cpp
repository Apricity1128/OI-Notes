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
const int mod=998244353;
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
const int N=4090; 
int inv[N],fac[N],g[5][N],a[N];
int binom(int a,int b) {
	return fac[a]*inv[b]%mod*inv[a-b]%mod;
}
signed main(){
//	fil();
	int n=read();
	for(int i=1;i<=4;i++) a[i]=read();//a=read(),b=read(),c=read(),d=read();
	inv[0]=fac[0]=1;
	int ans=0;
	for(int i=1;i<=1100;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;
	for(int i=0;4*i<=n;i++) {
//		memset(g,0,sizeof g);
		g[0][0]=1;
		for(int j=1;j<=4;j++) {
			for(int k=0;k<=n-4*i;k++) {	
				g[j][k]=0;		
				for(int t=0;t<=min(a[j]-i,k);t++) {
					g[j][k]+=g[j-1][k-t]*binom(k,t)%mod;
					g[j][k]%=mod;
				}
			}
		}		
		ans+=(sgn(i)*binom(n-3*i,i)%mod*g[4][n-4*i]%mod);
		ans%=mod;
	}
	cout<<ans%mod<<endl;
	return 0;
}

