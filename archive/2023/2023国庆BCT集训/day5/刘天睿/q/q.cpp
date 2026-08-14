#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("q.in","r",stdin);
	freopen("q.out","w",stdout);
}
struct node{
	int v,w;
};const int N=30;

vector<node>s[N];
bool vis[N];
int f[N],dep[N],siz[N],son[N],d[N],topf[N];
void dfs1(int x,int fa){
	dep[x]=dep[fa]+1;
	f[x]=fa;
	siz[x]=1;
	int maxson=-1;
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i].v;
		if(y==fa) continue;
		d[y]=d[x]+s[x][i].w;
		dfs1(y,x);
		siz[x]+=siz[y]; 
		if(siz[y]>maxson) {
			maxson=siz[y];
			son[x]=y;
		} 
	}
}
int n;
void dfs2(int x,int top){
	topf[x]=top;
	if(!son[x]) return ;
	dfs2(son[x],top);
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
int dis[N][N];
int LCA(int x,int y){
	while(topf[x]!=topf[y]) {
		if(dep[topf[x]]<dep[topf[y]]) swap(x,y);
		x=f[topf[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
int res=0;
void dfs(int x,int ans){
	int sum=0;
	for(int i=1;i<=n;i++) {
		if(i==x) continue;
		int y=i;
		if(vis[y]) {
			sum++;
			continue;
		}
		vis[y]=1;
		dfs(y,ans+dis[i][x]);
		vis[y]=0;		
	}
	res=max(res,ans); 
}
signed main(){
	fil();
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	dfs1(1,0);
	dfs2(1,1);
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			dis[i][j]=d[i]+d[j]-2*d[LCA(i,j)];
		}
	}
	for(int i=1;i<=n;i++) {
		vis[i]=1;
		dfs(i,0);
		vis[i]=0;
	}
	cout<<res<<endl;
	return 0;
}

