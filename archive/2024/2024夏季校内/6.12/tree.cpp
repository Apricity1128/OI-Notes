// LUOGU_RID: 161926210
#include <bits/stdc++.h>
#define ll long long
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
const int N=1e5+5;
int siz[N],dep[N],_fa[N],top[N],son[N];
vector<int>s[N];
void dfs1(int x,int fa) {
	siz[x]=1;
	dep[x]=dep[fa]+1;_fa[x]=fa;
	int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
	}
} 
int id[N];
int cnt;
void dfs2(int x,int topf) {
	top[x]=topf;
	id[x]=++cnt;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int y:s[x]) {
		if(y==_fa[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
int lca(int x,int y) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=_fa[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
bool cmp(int a,int b) {
	return id[a]<id[b];
}
int sum[N];
int key[N];
vector<int>g[N];
void dfs3(int x,int fa,int tot) {
//	cout<<x<<" "<<tot<<endl;
	sum[x]=tot;
	tot+=key[x];
	for(int y:g[x]) {
		if(y==fa) continue;
		dfs3(y,x,tot);
	}
}
vector<int>vec,ask;
ll dp[N][310];
const int mod = 1e9+7 ;

void work() {
	int k=read(),m=read(),r=read();
	vec.clear();ask.clear();
	vec.push_back(r);
	for(int i=1;i<=k;i++) {
		int x=read();vec.push_back(x);
		key[x]=1;
		ask.push_back(x);
	}	
	sort(vec.begin(),vec.end(),cmp);
	for(int i=1;i<=k;i++) {
		vec.push_back(lca(vec[i-1],vec[i]));
	}
	sort(vec.begin(),vec.end(),cmp);
	vec.erase(unique(vec.begin(),vec.end()),vec.end());
	for(int x:vec) g[x].clear();
//	puts("vt:");
	for(int i=1;i<vec.size();i++) {
		int x=vec[i],y=vec[i-1];
//		cout<<x<<" "<<lca(x,y)<<endl;
		g[x].push_back(lca(x,y));
		g[lca(x,y)].push_back(x);
	}
//	cout<<endl;
	dfs3(r,0,0);
	for(int x:vec) g[x].clear();
	sort(ask.begin(),ask.end(),cmp);
	ll ans=0;
	dp[0][0]=1;
	for(int i=1;i<=ask.size();i++) {
		for(int j=0;j<=m;j++) {
			int x=ask[i-1];
//			cout<<x<<" "<<sum[x]<<endl; 
			key[x]=0;
			dp[i][j]=(dp[i-1][j-1]%mod+max(0,j-sum[x])%mod*dp[i-1][j]%mod)%mod;
			if(i==ask.size()) ans+=dp[i][j],ans%=mod;
		}
	}
	printf("%lld\n",ans);
}
int main(){
	//fil();
	int n=read(),q=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	dfs1(1,0);dfs2(1,1);
	for(int i=1;i<=q;i++) work();
	return 0;
}
