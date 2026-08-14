#include<bits/stdc++.h>
#define ll long long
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
	freopen("snake.in","r",stdin);
	freopen("snake.out","w",stdout);
}
int n,u0,v0;
const int N=1e5+500;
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
int top[N];
//int tot;
void pre_dfs(int x,int topf) {
	top[x]=topf;
//	id[x]=++tot;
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
int dp[1110][1110];
void dfs1(int u,int v) {
	//u:head,v:tail
	if(dp[u][v]) return ;
	dp[u][v]=1;
	int _lca=lca(u,v);
	if(_lca==u) {
		//LEN=2?
		for(int y:s[u]) {
			if(y==f[u]) dfs1(f[u],f[v]);
			else {
				if(lca(y,v)==y) {
					for(int z:s[v]) {
						if(z!=f[v]) dfs1(y,z);
					}
				}
				else dfs1(y,f[v]);
			}
		}
		return ;
	}
	if(_lca==v) {
		for(int y:s[v]) {
			if(y==f[v]) dfs1(f[u],f[v]);
			else {
				if(lca(y,u)==y) {
					for(int z:s[u]) {
						if(z!=f[u]) dfs1(z,y);
					}
				}
				else dfs1(f[u],y);
			}
		}
		return ;
	}
	for(int y:s[u]) {
		if(y==f[u]) {
			for(int z:s[v]) if(z!=f[v]) dfs1(y,z);
		}else{
			dfs1(y,f[v]);
		}
	}
}
void work1() {
	for(int i=0;i<n+10;i++) {
		for(int j=0;j<n+10;j++) dp[i][j]=0;
	}
	dfs1(u0,v0);
	if(dp[v0][u0]) {
		puts("YES");
	}else {
		puts("NO");
	}
}
void work2() {
	if(u0==1||v0==1) {
		puts("YES");
	} else{
		puts("NO");
	}
}
map<int,int>mp[N];
void dfs3(int u,int v) {
	//u:head,v:tail
	if(mp[u].find(v)!=mp[u].end()) return ;
	mp[u][v]=1;
	int _lca=lca(u,v);
	if(_lca==u) {
		//LEN=2?
		for(int y:s[u]) {
			if(y==f[u]) dfs3(f[u],f[v]);
			else {
				if(lca(y,v)==y) {
					for(int z:s[v]) {
						if(z!=f[v]) dfs3(y,z);
					}
				}
				else dfs3(y,f[v]);
			}
		}
		return ;
	}
	if(_lca==v) {
		for(int y:s[v]) {
			if(y==f[v]) dfs3(f[u],f[v]);
			else {
				if(lca(y,u)==y) {
					for(int z:s[u]) {
						if(z!=f[u]) dfs3(z,y);
					}
				}
				else dfs3(f[u],y);
			}
		}
		return ;
	}
	for(int y:s[u]) {
		if(y==f[u]) {
			for(int z:s[v]) if(z!=f[v]) dfs3(y,z);
		}else{
			dfs3(y,f[v]);
		}
	}
}
int tag[N];
bool cmp(int x,int y) {
	return siz[x]>siz[y];
}
void work3() {
	memset(tag,0,sizeof tag);
	vector<int>vv;
	for(int i=0;i<s[1].size();i++) {
		int y=s[1][i];
		if((lca(y,u0)==y)||(lca(y,v0)==y)) {
			vv.push_back(y);
		}
	}
	sort(s[1].begin(),s[1].end(),cmp);
	int t=s[1].size();
	for(int i=0;i<min(5,t);i++) tag[i]=1;
	vector<int>vec;
	for(int i=0;i<s[1].size();i++) {
		if(tag[i]) vec.push_back(s[1][i]);
	}
	
	s[1].clear();	
	for(int x:vv) s[1].push_back(x);
	for(int x:vec) s[1].push_back(x);
	for(int x:s[1]) {
//		cout<<siz[x]<<" ";
	} 
//	cout<<endl;
// 	return ;
	for(int i=0;i<=n+10;i++) mp[i].clear();
//	cout<<s[1].size()<<" ";
	dfs3(u0,v0);
	if(mp[v0][u0]==1) {
		puts("YES");
	}else{
		puts("NO");
	}
}
void work() {
	n=read(),u0=read(),v0=read();
	if(u0==v0) {
		puts("YES");return ;
	}
	for(int i=0;i<=n+10;i++) f[i]=son[i]=siz[i]=dep[i]=top[i]=0,s[i].clear();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs0(1,0);
	pre_dfs(1,1);
//	return ;
	if(n<=1000) work1();
	else if(s[1].size()==n) {
		work2();	
	} else{
		work3();
	}
}
int main() {
	fil();
	int T=read();
	while(T--) {
		work();
	}
	return 0;
}

