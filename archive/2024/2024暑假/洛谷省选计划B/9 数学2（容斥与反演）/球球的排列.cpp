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
bool pan(int x) {
	int t=sqrt(x);
	if(t*t==x) {
		return 1;
	}return 0;
}
int cnt,sum;
int vis[4000];
const int N=600,mod=1e9+7;
vector<int>s[N];
int a[N];
void dfs(int x) {
	if(vis[x]) return ;
	vis[x]=1;	sum++;

	for(int y:s[x]) {
		dfs(y);
	}
}
int ksm(int a,int b) {
	a=a%mod;
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
#define sgn(x) (((x)%2==0?1:(mod-1)))
int inv[N],fac[N],f[N][N],S[N];
int binom(int a,int b) {
	return fac[a]*inv[b]%mod*inv[a-b]%mod;
}
int b[N];
signed main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) b[i]=read();
	for(int i=1;i<=n;i++) {
		for(int j=i+1;j<=n;j++) {
			if(pan(b[i]*b[j])) {
				s[i].push_back(j);s[j].push_back(i);
			}
		}
	}
	fac[0]=inv[0]=1;
	for(int i=1;i<=500;i++) fac[i]=fac[i-1]*i%mod,inv[i]=ksm(fac[i],mod-2)%mod; 
	for(int i=1;i<=n;i++) {
		if(!vis[i]) cnt++,sum=0,dfs(i),a[cnt]=sum;
	}
	
	int m=cnt;
	for(int i=1;i<=m;i++) S[i]=S[i-1]+a[i];
	f[0][0]=1;
	for(int i=1;i<=m;i++) {
		for(int j=0;j<=S[i];j++) {
			for(int k=0;k<=min(a[i],j);k++) {
				f[i][j]+=f[i-1][j-k]*ksm(fac[a[i]-k],mod-2)%mod*binom(a[i]-1,k)%mod;
				f[i][j]%=mod;
			}
		}
	}
	int ans=0;
	for(int i=0;i<=n;i++) {
		ans+=(fac[n-i]*f[m][i]%mod*sgn(i)%mod);
		ans%=mod;
	}
	for(int i=1;i<=m;i++) {
		ans=(ans*fac[a[i]]%mod);
	}
	ans%=mod;
	cout<<ans;
	
	return 0;
}

