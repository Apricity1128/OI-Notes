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
int n;
const int N=5e5+500;
char s[N],x[N],y[N];
int hs[N];
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int mod=1222827239;
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
void work(){
	scanf("%s",s+1);
	n=strlen(s+1);
	scanf("%s",x+1);
	int l1=strlen(x+1);
	scanf("%s",y+1);
	int l2=strlen(y+1);
	int sx=0,sy=0,tx=0,ty=0;
	for(int i=1;i<=l1;i++) {
		if(x[i]=='0') sx++;else tx++; 
	}
	for(int i=1;i<=l2;i++) {
		if(y[i]=='0') sy++;else ty++; 
	}	
	if(tx==ty) {
		if(sx==sy) return puts("Yes"),void();
		else return puts("No"),void();
	}
	if((sy-sx)*(tx-ty)<0) {
		return puts("No"),void();
	}
	if((n*(sy-sx))%(tx-ty)!=0) {
		return puts("No"),void();
	}
	int m=n*(sy-sx)/(tx-ty);
	if(m==0) {
		return puts("Yes"),void();
	}
	int base=31;
	for(int i=1;i<=n;i++) {
		hs[i]=hs[i-1]*base%mod+s[i];
		hs[i]%=mod;
	}
	int hm=0;
	if(m<=n) {
		hm=hs[m];
	}else{
		int k=m/n,b=m%n;
		while(k--) {
			hm=(hm*ksm(base,n)%mod)+hs[n];
			hm%=mod;
		}
		hm=(hm*ksm(base,b)%mod+hs[b])%mod;
	}
	int hx=0,hy=0;
	for(int i=1;i<=l1;i++) {
		if(x[i]=='0') hx=(hx*ksm(base,n)%mod+hs[n])%mod;else hx=(hx*ksm(base,m)%mod+hm)%mod; 
	}
	for(int i=1;i<=l2;i++) {
		if(y[i]=='0') hy=(hy*ksm(base,n)%mod+hs[n])%mod;else hy=(hy*ksm(base,m)%mod+hm)%mod; 
	}	
	if(hx==hy) {
		puts("Yes");
	}else{
		puts("No");
	}
}
signed main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}

