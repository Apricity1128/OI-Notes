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
const int N=4e5+5005;
int siz[N],top[N],dep[N],f[N],son[N];
vector<int>s[N];
void dfs1(int x,int fa) {
	siz[x]=1;
	f[x]=fa;
	dep[x]=dep[fa]+1;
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
	id[x]=++cnt;
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int y:s[x]) {
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
int lca(int a,int b) {
	while(top[a]!=top[b]) {
		if(dep[top[a]]<dep[top[b]]) swap(a,b);
		a=f[top[a]];
	}
	if(dep[a]>dep[b]) swap(a,b);
	return a;
}
bool cmp(int x,int y) {
	return id[x]<id[y];
}
int vis[N];
vector<int>sp[N];
int ct,ans;
int c[N];
void dfs3(int x,int fa,int col) {
	vis[x]=1;
	for(int y:sp[x]) {
		if(vis[y]) continue;
		if(c[y]==col) {
			ct++;continue;
		} 
		dfs3(y,x,col);
	}
}
vector<int>col[N],vec[N];
int n;
void build() {	
	int ret=0;
	for(int i=1;i<=n;i++) {
		sort(col[i].begin(),col[i].end(),cmp);
		for(int j=0;j<col[i].size();j++) {
			vec[i].push_back(col[i][j]);
			if(j>0) vec[i].push_back(lca(col[i][j],col[i][j-1]));
		}		
		sort(vec[i].begin(),vec[i].end(),cmp);
		vec[i].erase(unique(vec[i].begin(),vec[i].end()),vec[i].end());
		for(int j=1;j<vec[i].size();j++) {
			int l=lca(vec[i][j],vec[i][j-1]);
			sp[l].push_back(vec[i][j]);
			sp[vec[i][j]].push_back(l);
		}
		/*for(int x:vec[i]) {
			cout<<vis[x]<<" ";
		}*/
		for(int x:vec[i]) {
			if(c[x]!=i&&!vis[x])  {
				dfs3(x,x,i),ans+=ct*(ct-1)/2;
				ct=0;
			}
			for(int y:sp[x]) {
				if(c[y]==c[x]&&c[y]==i) ret++;
			}
		}
		for(int j=1;j<vec[i].size();j++) {
			int l=lca(vec[i][j],vec[i][j-1]);
			sp[l].clear();
		}
		for(int x:vec[i]) vis[x]=0,sp[x].clear();
	}
	printf("%lld\n",ans+ret/2);
}
void work() {
	n=read();
	ans=0;
	for(int i=1;i<=n;i++) {
		c[i]=dep[i]=f[i]=id[i]=siz[i]=son[i]=top[i]=vis[i]=0;
		vec[i].clear(),sp[i].clear(),s[i].clear(),col[i].clear();
	}
	for(int i=1;i<=n;i++) c[i]=read(),col[c[i]].push_back(i);
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	} 
//	for(int i=1;i<=n;i++) {
//		if(c[f[i]]==c[i]) ans++;
//	}
	dfs1(1,0);dfs2(1,1);
	build();
}
signed main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}
/*
1
21
19 17 17 12 13 3 9 13 13 16 18 14 10 16 9 1 4 5 6 15 16
12 14
3 9
17 20
8 15
9 13
6 10
16 11
5 19
12 11
5 21
12 2
4 8
7 10
12 18
8 1
11 13
9 17
7 13
1 14
3 19
*/
