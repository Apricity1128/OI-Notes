#include <iostream>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
const int mod=998244353,N=2e7+100;
int ksm(int a,int b){
	if(b==1) return a;
	int s=1ll*ksm(a,b/2);
	s=1ll*s*s%mod;
	if(b&1) s=1ll*s*a%mod;
	return s;
}
//
int jc[N],ny[N],s[N],sv[N];
signed main(){
//	fil();
	int n=read(),p=read();
if(p==1){jc[0]=1;
	ny[0]=1;
	s[0]=1;
	for(int i=1;i<=n+10;i++) {
		jc[i]=1ll*jc[i-1]*i%mod;
		s[i]=1ll*s[i-1]*jc[i]%mod;
	}
	sv[n]=1ll*ksm(s[n],mod-2)%mod;
	for(int i=n;i>=1;i--) sv[i-1]=1ll*sv[i]*jc[i]%mod;
	for(int i=1;i<=n;i++) ny[i]=1ll*sv[i]*s[i-1]%mod;
	int sum=0;
	for(int i=0;i<=n;i++) {
		int x=(n-2*i);
		if(x<0) x=-x;
		if(i==0||i==n) sum+=x;
		else sum+=(1ll*x*jc[n]%mod*1ll*ny[n-i]%mod*1ll*ny[i]%mod)%mod; 
		sum%=mod;
	}
	int di=ksm(2,n)%mod,nd=ksm(di,mod-2)%mod;
	cout<<1ll*sum*nd%mod<<endl;
}else{
	cout<<1ll*n%mod<<endl;
}
	return 0;
}
