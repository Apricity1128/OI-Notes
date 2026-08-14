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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e5+100;
int rt[N],a[N];
namespace seg {
	struct tree {
		int val,ls,rs;
	} t[N*64];
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
#define Mid (l+r>>1)
	int cnt;
	void update(int &p,int pre,int l,int r,int x,int k) {
		p=++cnt;
		t[p]=t[pre];
		if(l==r) {
			t[p].val=k;
			return ;
		}
		if(x<=Mid) update(ls(p),ls(pre),l,Mid,x,k);
		else update(rs(p),rs(pre),Mid+1,r,x,k);
	}
	int query(int p,int l,int r,int x) {
		if(l==r) {
			return t[p].val;
		}
		if(x<=Mid) return query(ls(p),l,Mid,x);
		else return query(rs(p),Mid+1,r,x);
	}
}
vector<int>s[N];
using namespace seg;
int dep[N];
int n;
namespace LCA {
	int id[N],father[N],siz[N],top[N],son[N];
	void dfs1(int x,int fa) {
		dep[x]=dep[fa]+1;
		father[x]=fa;
		siz[x]=1;
		int maxson=-1;
		for(int y:s[x]) {
			if(y==fa) continue;
			dfs1(y,x);
			if(siz[y]>maxson) {
				maxson=siz[y];
				son[x]=y;
			}	
			siz[x]+=siz[y];

		}
	}
	int tot;
	void dfs2(int x,int topf) {
		top[x]=topf;
		if(!son[x]) return ;
		dfs2(son[x],topf);
		for(int y:s[x]) {
			if(y==father[x]||y==son[x]) continue;
			dfs2(y,y);
		}
	}
	int lca(int u,int v) {
		while(top[u]!=top[v]) {
			if(dep[top[u]]<dep[top[v]]) swap(u,v);
			u=father[top[u]];
		}
		if(dep[u]<dep[v]) return u;
		else return v;
	}
}
using namespace LCA;
int f[N];
void dfs(int x,int fa) {
	f[x]=fa;
	for(int y:s[x]) {
		if(y==fa) continue;
		update(rt[y],rt[x],1,n,a[y],y);
		dfs(y,x);
	}
}
int sum[N];
vector<int>mp[N];
void work() {
	n=read();
	for(int i=1;i<=n;i++) s[i].clear(),sum[i]=0,mp[i].clear();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	update(rt[1],0,1,n,a[1],1);
	dfs(1,0);
	int ans=0;
	for(int i=1;i<=n;i++) {
		int x=query(rt[f[i]],1,n,a[i]);
		mp[x].push_back(a[i]);
	}
	for(int i=1;i<=n;i++) sort(mp[i].begin(),mp[i].end());
	for(int i=1;i<=n;i++) {
		cout<<i<<"\n";
		int las=-1;
		for(int j=0;j<mp[i].size();j++) {
			int x=mp[i][j];
			cout<<x<<" ";
			if(las==-1) {
				las=0;
				continue;
			}
			if(x!=mp[i][las]) {
				ans=ans+(j-las)*(j-las-1)/2;
				ans+=(j-las);
				las=j;
			}
		}
		cout<<endl;		if(las==-1) continue;

		int j=mp[i].size();
		ans=ans+(j-las)*(j-las-1)/2;
		ans+=(j-las);
		cout<<"!:"<<ans<<endl;
	}
	cout<<ans<<endl;
}
int main(){
	int t=read();
	while(t--) work();
	//fil();
	return 0;
}

