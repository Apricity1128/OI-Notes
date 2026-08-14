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
}const int mod=998244353;

int ksm(int a,int b) {
	a=a%mod;
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int a[20],b[20],f[20];
vector<int>s[20];
void dfs(int x,int fa,int S) {
	if(S&(1<<x-1)) return ;
	int suma=0,sumb=0;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x,S);
		suma+=a[y],sumb+=b[y];
		suma%=mod,sumb%=mod;
	}
	int t=ksm(s[x].size()-suma+mod,mod-2);
	a[x]=t;
	b[x]=t*(sumb+s[x].size())%mod;
}
void dfs2(int x,int fa,int S) {
	if(S&(1<<x-1)) {
		f[x]=0;return ;
	}else f[x]=a[x]*f[fa]+b[x];
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs2(y,x,S);
	}
}
int sgn(int x) {
	if(x%2==1) return mod-1;
	else return 1;
}
const int N=1e6+5;
int p[N];
signed main(){
//	fil();
	int n=read(),m=read(),rt=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	for(int i=0;i<(1<<n);i++) {
		dfs(rt,0,i);
		dfs2(rt,0,i);	
		p[i]=f[rt]*sgn(__builtin_popcount(i)+1)%mod;
		memset(f,0,sizeof f);memset(a,0,sizeof a);memset(b,0,sizeof b);
	}
	for(int i=0;i<n;i++) {
		for(int j=0;j<(1<<n);j++) {
			if(j&(1<<i)) p[j]+=p[j^(1<<i)],p[j]%=mod;
		}
	}
	
	for(int i=1;i<=m;i++) {
		int k=read(),S=0;
		for(int j=1;j<=k;j++) {
			S|=(1<<read()-1); 
		}
		printf("%lld\n",p[S]);
	}
	
	return 0;
}

