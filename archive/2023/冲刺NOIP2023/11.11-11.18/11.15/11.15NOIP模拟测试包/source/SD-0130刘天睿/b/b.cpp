#include <bits/stdc++.h>
#define int long long 
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("b.in","r",stdin);
	freopen("b.out","w",stdout);
}
int mod1,mod2;
struct ma{
	int a[2][2];
	ma() {
		a[0][0]=a[0][1]=a[1][1]=a[1][0]=0;
	}
	int * operator [] (int x) {
		return a[x];
	}
	ma operator * (const ma b) const{
		ma c;
		for(int i=0;i<2;i++) {
			for(int j=0;j<2;j++) {
				for(int k=0;k<2;k++) {
					c[i][j]=(c[i][j]+a[i][k]*b.a[k][j]%mod1)%mod1;  //mod phi
				}
			}
		}	
		return c;
	}
}a1,b;
ma ksm(ma a,int b){
	if(b==1) return a;
	ma s=ksm(a,b/2);
	s=s*s;
	if(b&1) s=s*a;
	return s;
}
int ksm2(int a,int b){
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm2(a,b/2)%mod2;
	s=s*s%mod2;
	if(b&1) s=s*a%mod2;
	return s; 
}
int x,y,n,m;
signed main() {
	fil();
	x=read(),y=read(),n=read(),m=read();
	int mm=m;
	int phi=m;
	for(int i=2;i*i<=m;i++) {
		if(m%i) continue;
		phi=phi/(i)*(i-1);
		while(m%i==0) m/=i;
	}	
	if(m>1) phi=phi/m*(m-1);
	mod1=phi;
	mod2=mm;
	int q1=0,q2=0;
	if(n>=4) {
		a1[0][0]=1,a1[0][1]=1;
		b[0][0]=1,b[0][1]=1,b[1][0]=1,b[1][1]=0;
		ma c=a1*ksm(b,n-3);
		q1=c[0][1],q2=c[0][0];
	}else{
		if(n==1) q1=1,q2=0;
		if(n==2) q1=0,q2=1;
		if(n==3) q1=1,q2=1;
	}
	if(__gcd(x,mm)!=1){
//		cout<<2;
		q1+=phi;
	} 
	if(__gcd(y,mm)!=1) {
//		cout<<2;
		q2+=phi;
	}
	int a=ksm2(x,q1),bb=ksm2(y,q2);
	cout<<a*bb%mod2;
	return 0;
}

