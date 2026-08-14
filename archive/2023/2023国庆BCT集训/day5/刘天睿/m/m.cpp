#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("t.in","r",stdin);
//	freopen("m.out","w",stdout);
}const int mod=998244353,N=1e6+100;

int ksm(int a,int b){
	if(b==1) return a;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
int ny(int x) {
	return ksm(x,mod-2)%mod;
}
int a[N],qz[N],hz[N],qzz[N];
signed main(){
//	fil();
	int n=read(),p=read(),ans=0,s=0;
	for(int i=1;i<=n;i++) {
		a[i]=read(),s=s+a[i];
		s%=mod;
		qz[i]=qz[i-1]+a[i];
		qzz[i]=qzz[i-1]+a[i]*i%mod;
		qz[i]%=mod;
		qzz[i]%=mod;
	}
	int hzz=0;
	for(int i=n;i>=2;i--){
		hz[i]=hz[i+1]+a[i];
		hzz+=hz[i];
		hz[i]%=mod;
		hzz%=mod;
	}
	if(p==1){
		for(int i=1;i<=n;i++) {
			ans+=(a[i]*(i*qz[i-1]%mod-qzz[i-1]%mod+hzz+mod)%mod)%mod;
			ans%=mod;
			hzz=(hzz-hz[i+1]+mod)%mod;
		}		cout<<ans*ny(s*s%mod)%mod<<endl;

	}

	else{
		
	
	ans=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			int t=i-j;
			if(t<0) t=-t;
			if(p==2) t=t*t%mod;
			t=(t+mod)%mod;
			ans+=t%mod*(a[i]*a[j]%mod)%mod;
			ans%=mod;
		}
	}
	cout<<ans*ny(s*s%mod)%mod;}
	return 0;
}

