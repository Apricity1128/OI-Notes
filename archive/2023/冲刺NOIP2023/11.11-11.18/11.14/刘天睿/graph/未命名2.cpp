#include <bits/stdc++.h>
#define int long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=(c=='-'?-1:1);
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("qlr.in","r",stdin);
	freopen("qlr.out","w",stdout);
}
int phi,mod;
int ksm(int a,int b){
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s;
}
signed main() {
	//fil();
	int a=read(),m=read();
	phi=m,mod=m;
	for(int i=2;i*i<=m;i++) {
		if(phi%i) continue;
		phi=phi/i*(i-1);
		while(m%i==0) m=m/i;
	} 
	if(m>1) phi=phi/m*(m-1);
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) {
		h=h*10%phi+(c^48)%phi;
		h=h%phi;
		c=getchar();
	}
	int x=ksm(a,h)%mod;
	if(__gcd(a,m)!=1) x=x*ksm(a,phi)%mod;
//	cout<<ksm(a,h); 
	cout<<x;
	return 0;
}

