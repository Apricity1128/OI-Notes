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
struct edge{
	int u,v,w;
};
const int N=5e5+50;
edge e[N];
struct node{
	int v,w;
};
int f[N];
int find(int x) {
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
vector<node>s[N],g[N];
int fa[N][21];
pii val[N][21];
int dep[N];
const int inf=0;
void dfs(int x,int _fa) {
	fa[x][0]=_fa;
	dep[x]=dep[_fa]+1;
	for(int i=0;i<g[x].size();i++) {
		int y=g[x][i].v,w=g[x][i].w;
		if(y==_fa) continue;
		val[y][0].fi=w;val[y][0].se=inf;
		dfs(y,x);
	}
}
pii upd(pii a,pii b) {
	vector<int>c(4);
	c[0]=a.fi,c[1]=a.se,c[2]=b.fi,c[3]=b.se;
	sort(c.begin(),c.end());
	return {c[3],c[2]};
}
int lca(int u,int v) {
	if(dep[u]<dep[v]) swap(u,v);
	int x=dep[u]-dep[v];
	for(int i=19;i>=0;i--) {
		if((1<<i)<=x) x-=(1<<i),u=fa[u][i];
	}
	if(u==v) return u;
	for(int i=19;i>=0;i--) {
		if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
	}
	return fa[u][0];
}
pii qry(int u,int v) {
	if(dep[u]<dep[v]) swap(u,v);
	int x=dep[u]-dep[v];
	pii ans={inf,inf};
	for(int i=19;i>=0;i--) {
		if((1<<i)<=x) x-=(1<<i),ans=upd(ans,val[u][i]),u=fa[u][i];
	}
	if(u==v) return ans;
	for(int i=19;i>=0;i--) {
		if(fa[u][i]!=fa[v][i]) ans=upd(ans,upd(val[u][i],val[v][i])),u=fa[u][i],v=fa[v][i];
	}
	return upd(ans,upd(val[u][0],val[v][0]));
}int inq[N];
signed main(){
	//fil();
	int n=read(),m=read();
	int tot=0;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		if(u==v) continue;
		e[++tot]={u,v,w};
		s[u].push_back(node{v,w});
		s[v].push_back({u,w});
	}
	sort(e+1,e+1+tot,[](edge a,edge b) {
		return a.w<b.w;
	});
	for(int i=1;i<=n;i++) f[i]=i;
	int ans=0;
	for(int i=1;i<=tot;i++) {
		int u=e[i].u,v=e[i].v,w=e[i].w;
		int x=find(u),y=find(v);
		if(x==y) continue;
		f[x]=y;
		inq[i]=1;
		g[u].push_back(node{v,w});g[v].push_back(node{u,w});ans+=w;
	}
	memset(val,0x3f,sizeof val);
	dfs(1,0);
	for(int i=1;i<=19;i++) {
		for(int j=1;j<=n;j++) {
			fa[j][i]=fa[fa[j][i-1]][i-1];
			val[j][i]=upd(val[j][i-1],val[fa[j][i-1]][i-1]);
		}
	}
	int res=1e17;
//	cout<<ans<<"\n";
	for(int i=1;i<=tot;i++) {
		int u=e[i].u,v=e[i].v,w=e[i].w;
		if(inq[i]) continue;
		pii tmp=qry(u,v);
//		cout<<u<<" "<<v<<" "<<tmp.fi<<" "<<tmp.se<<"\n";
		if(w==tmp.fi) {
			res=min(res,ans+w-tmp.se);
		}else res=min(res,ans+w-tmp.fi);
	}
	cout<<res<<"\n";
	return 0;
}
