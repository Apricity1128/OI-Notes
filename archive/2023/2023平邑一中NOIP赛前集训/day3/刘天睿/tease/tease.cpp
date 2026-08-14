#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tease.in","r",stdin);
	freopen("tease.out","w",stdout);
}
const int N=2050;
int f[N];
int n;
const int mod=998244353;
int a[N];
void work1() {
	f[1]=0,f[2]=1;
	for(int i=3;i<=n;i++) {
		f[i]=(f[i-1]+f[i-2])%mod*(i-1)%mod;
	}
	int ans=(f[n]+mod)%mod;
	cout<<ans<<endl;
}
int fac[N],inv[N];
int C(int n,int m) {
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
int ksm(int a,int b){
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s;
}
int chose[N],siz[N],res;
void dfs(int len,int tag) {
	if(len==n) {
//		if(tag==0) return ;
//		for(int i=1;i<=n;i++) {
//			cout<<chose[i]<<" ";
//		}
//		cout<<endl;
		int ans=1,cnt=0;
		for(int i=1;i<=n;i++) {
			if(chose[i]) siz[a[i]]--;
			if(!chose[i]) cnt++;
		}
//		for(int i=1;i<=n;i++) cout<<siz[i]<<" ";
//		cout<<endl;
		int tt=n-cnt;
		for(int i=1;i<=n;i++) {
			if(siz[i]==0) continue;
			ans=ans*C(cnt,siz[i])%mod;
			
			//C
			cnt-=siz[i];
		}
//		cout<<cnt<<endl;
		for(int i=1;i<=n;i++) {
			if(chose[i]) siz[a[i]]++;
		}
		if(tt%2==0) res=(res+ans)%mod;
		else res=(res-ans+mod)%mod;
		return ;
	}
	chose[len+1]=0;
	dfs(len+1,tag);
	chose[len+1]=1;
	dfs(len+1,tag+1);
	chose[len+1]=0;
} 
void work2() {
	for(int i=1;i<=n;i++) siz[a[i]]++;
	dfs(0,0);
	cout<<res<<endl;
}
signed main(){
	fil();
	n=read();
	fac[0]=1,inv[0]=1;
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;
	if(n<=20) work2();
	else work1();
	return 0;
}
