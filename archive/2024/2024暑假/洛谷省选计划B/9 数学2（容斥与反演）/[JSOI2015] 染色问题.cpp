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
int n,m,c;
const int mod=1e9+7;
const int N=550;
int ksm(int a,int b) {
	a=a%mod;
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
#define sgn(x) (((x)%2==0?1:-1))
int inv[N],fac[N],f[N];
int binom(int a,int b) {
	return fac[a]*inv[b]%mod*inv[a-b]%mod;
}
signed main(){
//	fil();
	n=read(),m=read(),c=read();
	fac[0]=inv[0]=1;
	for(int i=1;i<=500;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;
	for(int i=0;i<=c;i++) {
		for(int j=1;j<=m;j++) {
			f[i]=(f[i]+binom(m,j)*ksm((ksm(i+1,j)%mod-1+mod)%mod,n)%mod*sgn(m-j)+mod)%mod;
		}
	}
	int ans=0;
	for(int i=0;i<=c;i++) {
		ans=(ans+binom(c,i)*f[i]%mod*sgn(c-i)+mod)%mod;
	}
	cout<<ans<<endl;
	return 0;
}

