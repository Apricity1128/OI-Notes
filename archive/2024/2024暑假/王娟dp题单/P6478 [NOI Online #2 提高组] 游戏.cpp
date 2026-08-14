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
int n; 
const int N=5050,mod=998244353;
int f[N][N],g[N][N],siz[N],siz0[N],fac[N],inv[N];
char str[N];
vector<int>s[N];
void dfs(int x,int fa) {
	siz[x]=1;
	siz0[x]=(str[x]=='0');
	f[x][0]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		int nx=siz[x]+siz[y];
		for(int i=0;i<=siz[x];i++) {
			for(int j=0;j<=siz[y]&&i+j<=nx;j++) {
				g[x][i+j]=(g[x][i+j]+f[x][i]*f[y][j]%mod)%mod;
			}
		}
		for(int i=0;i<=siz[x]+siz[y];i++) {
			(f[x][i]=g[x][i])%=mod;g[x][i]=0;
		}
		siz[x]+=siz[y],siz0[x]+=siz0[y];
	}
	for(int i=min(siz0[x],siz[x]-siz0[x]);i>=1;i--) {
		if(str[x]=='1') {
			f[x][i]=(f[x][i]+f[x][i-1]*(siz0[x]-(i-1))%mod)%mod;
		}else {
			f[x][i]=(f[x][i]+f[x][i-1]*(siz[x]-(siz0[x])-(i-1))%mod)%mod;
		}
	}
}
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int binom(int a,int b) {
	return fac[a]*inv[b]%mod*inv[a-b]%mod;
}
int sgn(int x) {
	if(x%2==0) return 1;
	return mod-1;
}
signed main(){
//	fil();
	n=read();
	scanf("%s",str+1);
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	fac[0]=inv[0]=1;
	for(int i=1;i<=n;i++) fac[i]=fac[i-1]*i%mod;
	inv[n]=ksm(fac[n],mod-2);
	for(int i=n;i>=1;i--) inv[i-1]=inv[i]*i%mod;
	dfs(1,0);
	for(int k=0;k<=n/2;k++) {
		int ans=0;
		for(int i=k;i<=n/2;i++) {
			ans=(ans+binom(i,k)*sgn(i-k)%mod*(f[1][i]*fac[n/2-i]%mod)%mod)%mod;
		}
		cout<<ans<<"\n";
	}
	return 0;
}
