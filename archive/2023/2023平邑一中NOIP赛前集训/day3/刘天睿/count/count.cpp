#include <bits/stdc++.h>
#define int __int128
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("count_ex.in","r",stdin);
//	freopen("count.out","w",stdout);
}
int mod;
int ksm(int a,int b){
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s;
}
const int N=1e7+100;
int fac[N],inv[N];
int C(int n,int m) {
	if(n<m) return 0;
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
int lucas(int n,int m){
	if(n==0) return 1;
	if(m==0) return 1;
	return lucas(n/mod,m/mod)*C(n%mod,m%mod)%mod;
}
int mul[N],binv[N];
void write(int x) {
	if(x==0) {
		return ;
	}
	write(x/10);
	putchar(x%10+'0');
}
signed main(){
//	fil();
	int n=read(),m=read();
	mod=read();inv[0]=fac[0]=1;
	mul[0]=1;
	for(int i=1;i<mod;i++) fac[i]=fac[i-1]*i%mod,mul[i]=mul[i-1]*fac[i]%mod;
	inv[mod-1]=ksm(fac[mod-1],mod-2);
	for(int i=mod-2;i>=1;i--) inv[i]=inv[i+1]*(i+1)%mod;//binv[i-1]=binv[i]*fac[i];
//	n%=mod,m%=mod;
	int a1=lucas(m,n-1); // 选哪些数作为单调递增和单调递减 
	int a2=ksm(2,n-3); //往左放or往右放 
	int a3=(n-2); //选出的两个相等的数 的位置
	write(a1%mod*a2%mod*a3%mod);
	return 0;
}
