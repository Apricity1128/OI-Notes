#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("travel.in","r",stdin);
	freopen("travel.out","w",stdout);
}
const int N=1e5+500,SN=55;
int g[N][SN][20];
int dp[N][20];
struct node{
	int v,w,k;
};
vector<node>s[N];
bool cmp(node a,node b){
	return a.k<b.k;
}
int f[N],dep[N],siz[N],top[N],d[N],son[N];
void dfs1(int x,int fa){
	f[x]=fa;
	siz[x]=1;
	int maxson=-1;
	dep[x]=dep[f]+1;
	for(int i=1;i<=l)
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		dfs1(y,x);
		d[y]=d[x]+w;
		if(siz[y]>=maxson){
			maxson=siz[y];
			son[x]=y;
		}
		siz[x]==siz[y];
	}
}
void dfs2(int x,int topf){
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
int lca(int x,int y){
	while(top[x]!=top[y]){
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=fa[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
int main(){
	//fil();
	int n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	dfs1(1,0);
	dfs2(1,1);
	int m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		q[i]=node{u,v,w};
	}
	sort(q+1,q+1+m,cmp);
	int B=200;
	for(int i=1;i<=n;i++) dp[i][0]=f[i];
	for(int k=1;k<=19;k++) {
		for(int i=1;i<=n;i++) {
			dp[i][k]=dp[dp[i][k-1]][k-1];
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=2;j<=B;j++) {
			int u=fa[i];
			while(u&&d[i]-d[u]<=j) {
				g[i][j][0]=u;
				u=f[u];
			}
		}
	}
	for(int k=1;k<=19;k++) {
		for(int i=1;i<=) 
	}
	for(int i=1;i<=m;i++) {
		int u=q[i].v,v=q[i].w,w=q[i].k;
		if(!vis[w]) {
			
		}
		if(w>=B) {
			int l=lca(u,v);
			while(d[u]-d[l]>c) {
				int fu=u;
				for(int j=18;j>=0;j--) {
					if(d[u]-d[fu]<=c) {
						fu=dp[u][j];
					}
				}
				ans++;
				u=fu;
			}
			while(d[v]-d[l]>c) {
				int fv=v;
				for(int j=18;j>=0;j--) {
					if(d[v]-d[fv]<=c) {
						fv=dp[v][j];
					}
				}
				ans++;
				v=fv;
			}
			if(d[v]+d[u]-2*d[l]) ans+=(d[v]+d[u]-2*d[l]-1)/c+1;
		}
	}
	return 0;
}


