#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("dance.in","r",stdin);
	freopen("dance.out","w",stdout);
}
int mod,g;
int ksm(int a,int b) {
	if(b==1) return a;
	ll s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=1ll*s*a%mod;
	return s%mod;
}
int genshin(int x) {
	for(int i=1;i<mod-1;i++) {
		if(ksm(x,i)==1) return 0;	
	}
	return 1;
}
const int N=1e6+15,M=2e5+505;
bitset<M>s,t,ans; 
int n;
int a[N],b[N],w[N],c1,c2;
void work() {
	mod=read(),n=read();
	for(int i=1;i<=n;i++) {
		int op=read();
		if(op==0) a[++c1]=read();
		else b[++c2]=read();
	}
	for(int i=1;i<mod;i++) {
		//lg
		if(genshin(i)) {
			g=i;break;
		}
	}
	for(int i=1,j=g;i<mod;i++,j=1ll*j*g%mod) w[j]=i;
	int p=mod,tag=0;
	for(int i=1;i<=c2;i++) b[i]=w[b[i]];
	for(int i=1;i<=c1;i++) if(a[i]==0) tag=1;else a[i]=w[a[i]];
	sort(a+1,a+1+c1);sort(b+1,b+1+c2);
	int u=unique(a+1,a+1+c1)-a-1,v=unique(b+1,b+1+c2)-b-1;
	s[0]=1;
	for(int i=1;i<=v;i++) {
		t=s;
		s|=(t<<b[i]);s|=(t>>(p-1-b[i]));
	} 
	ans=s;
	for(int i=1;i<=u;i++) {
		ans|=(s<<a[i]);ans|=(s>>(p-1-a[i]));
	}
	int res=0;
	for(int i=0;i<p-1;i++) res+=ans[i];
	cout<<res+tag<<endl;
}
signed main(){
	fil();
	work();
	return 0;
}

