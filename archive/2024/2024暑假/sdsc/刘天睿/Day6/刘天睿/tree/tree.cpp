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
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1e5+500;
int n,k;
const int mod=998244353;
int f[N],dep[N],siz[N],son[N],id[N];
vector<int>s[N];
void dfs0(int x,int fa) {
	f[x]=fa;
	dep[x]=dep[fa]+1;
	siz[x]=1; 
	int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs0(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
	}
} 
int top[N],dfn[N],tot;
void pre_dfs(int x,int topf) {
	dfn[x]=++tot;
	top[x]=topf;
	if(!son[x]) return ;
	pre_dfs(son[x],topf);
	for(int y:s[x]) {
		if(y==f[x]||y==son[x]) continue;
		pre_dfs(y,y);
	}
}
int lca(int x,int y) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
} 
bool cmp(int x,int y) {
	return dfn[x]<dfn[y];
}
int dis(int x,int y) {
	return dep[x]+dep[y]-dep[lca(x,y)]*2;
}
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
namespace sub1{
	void work() {
		int res=0;
		for(int i=0;i<(1<<n);i++) {
			if(i==0) continue;
			vector<int>v;
			for(int j=1;j<=n;j++) {
				if((1<<j-1)&i) {
					v.push_back(j);
				}
			}
			sort(v.begin(),v.end(),cmp);
			vector<int>p;
			p.push_back(v.front());
			for(int i=1;i<v.size();i++) {
				p.push_back(v[i]);
				p.push_back(lca(v[i],v[i-1]));
			}
			int ans=0;
			sort(p.begin(),p.end(),cmp);
			p.erase(unique(p.begin(),p.end()),p.end());
			for(int i=1;i<p.size();i++) {
				int x=p[i],y=p[i-1];
				ans+=dis(x,lca(x,y));
				ans%=mod;
			}
			res+=ksm(ans,k)%mod;
			res%=mod;
		}
		int t=ksm(2,n);
		cout<<res*ksm(t,mod-2)%mod<<endl;
	}
} 
signed main() {
	fil();
	n=read(),k=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	} 
	dfs0(1,0);pre_dfs(1,1);
	if(n<=20) {
		sub1::work(); 
	} 
	return 0;
}

