#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("Itachi.in","r",stdin);
	freopen("Itachi.out","w",stdout);
}
const int N=5e5+5005;
vector<int>s[N];
int dp[N];
const int mod=1e9+7;
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
int fac[N],inv[N];
inline int binom(int n,int m) {
	if(n<m) return 0;
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
int siz[N],ans,n,k,f[N];
void dfs(int x,int fa) {
	siz[x]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
	}
	for(int y:s[x]) {
		if(y==fa) continue; 
		ans=(ans-binom(siz[y],k)*siz[x]%mod+mod)%mod;
		f[x]=(f[x]+binom(siz[y],k)%mod)%mod;
	}
	ans=(ans+binom(siz[x],k)*siz[x]%mod)%mod;
}
int _ans;
void dfs2(int x,int fa,int res) {
	_ans=(_ans+res)%mod;
	int sum=0;
	for(int y:s[x]) {
		if(y==fa) continue;
		int t=res;
		res=(res-binom(siz[x],k)*siz[x]%mod+(f[x]*siz[x])%mod+mod)%mod;
		res=(res-binom(siz[y],k)*siz[y]%mod+(f[y]*siz[y])%mod+mod)%mod;
		int t1=f[x],t2=f[y];
		f[x]=(f[x]-binom(siz[y],k)%mod+mod)%mod;
		siz[x]-=siz[y],siz[y]+=siz[x];
		f[y]=(f[y]+binom(siz[x],k)%mod)%mod;
		res=(res+binom(siz[x],k)*siz[x]%mod-f[x]*siz[x]%mod+mod)%mod;
		res=(res-f[y]*siz[y]%mod+binom(siz[y],k)*siz[y]%mod+mod)%mod;
		dfs2(y,x,res);
		res=t;
		f[x]=t1,f[y]=t2;
		siz[y]-=siz[x],siz[x]+=siz[y];
	}
}
signed main() {
//	fil();
	n=read(),k=read();
	fac[0]=inv[0]=1;
	for(int i=1;i<=n;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod;
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs(1,0);
	dfs2(1,0,ans); 
	cout<<_ans%mod<<endl;
	return 0;
}

