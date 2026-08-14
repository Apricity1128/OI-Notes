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
const int N=3e6+50,mod=998244353;
int fib[N],f[N];
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
signed main(){
//	fil();
	fib[0]=1,fib[1]=2;
	int m=2e6+100;
	for(int i=2;i<=m;i++) fib[i]=(fib[i-1]+fib[i-2])%mod;
	f[0]=1;
	for(int i=1;i<=m/2;i++) {
		f[i]=(f[i-1]*fib[2*i-1])%mod;
	} 
	int T=read();while(T--){
		int n=read(),m=read();
		int t=min(n,m);
		int s=f[t]*f[t]%mod;
		int k=max(n,m)-min(n,m);
		s=s*ksm(fib[2*t],k)%mod;
		cout<<s<<"\n";
	} 
	return 0;
}

