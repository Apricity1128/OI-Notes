#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=1e6+500,mod=998244353;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int n;
struct bit{
	#define lowbit(x) (x&-x) 
	int t[N];
	void add(int x,int k) {
		while(x<=n) (t[x]+=k)%=mod,x+=lowbit(x);
	}
	int qry(int x) {
		int res=0;
		while(x) (res+=t[x])%=mod,x-=lowbit(x);
		return res%mod;
	}
	int query(int l,int r) {
		return (qry(r)-qry(l-1)+mod)%mod;
	}
}t;
vector<int>s[N];
int mf[N],ms[N],dp[N];
void dfs(int x,int fa) {
	mf[x]=max(fa,mf[fa]),ms[x]=x;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		ms[x]=max(ms[x],ms[y]);
	}
}
void dfs2(int x,int fa) {
	if(mf[x]>x) dp[x]=0;
	else dp[x]=max(1ll,(t.query(mf[x]+1,x-1)+dp[mf[x]])%mod);
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs2(y,x);
		t.add(ms[y],dp[ms[y]]%mod);
	}
	for(int y:s[x]) if(y!=fa) t.add(ms[y],(-dp[ms[y]]+mod)%mod);
}
bool cmp(int x,int y) {
	return ms[x]<ms[y];
}
void work() {
	n=read();
	for(int i=1;i<=n;i++) dp[i]=0,s[i].clear(),t.t[i]=ms[i]=mf[i]=0;
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	dfs(1,0);
	for(int i=1;i<=n;i++) sort(s[i].begin(),s[i].end(),cmp);
	dp[1]=1;
	dfs2(1,0);
	printf("%lld\n",dp[n]);
}
signed main() {
//	fil();
	int T=read();while(T--) work();
	return 0;
}

