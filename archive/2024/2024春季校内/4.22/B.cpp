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
const int N=2e5+5;
struct node{
	int v,w;
};
int n,m;
vector<node>s[N];
int siz[N],dep[N],f[N],son[N],d[N]; 
void dfs1(int x,int fa) {
	siz[x]=1;
	dep[x]=dep[fa]+1;f[x]=fa; 
	int maxson=-1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		d[y]=d[x]+w;
		dfs1(y,x);
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
		siz[x]+=siz[y];
	}
}
int top[N];
void dfs2(int x,int topf) {
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
int lca(int u,int v) {
	while(top[u]!=top[v]) {
		if(dep[top[u]]<dep[top[v]]) swap(u,v);
		u=f[top[u]];
	}
	if(dep[u]>dep[v]) swap(u,v);return u;
}
int dis(int x,int y) {
	return d[x]+d[y]-2*d[lca(x,y)];
}
int ms[N],vis[N],_rt;
void getsiz(int x,int fa,int tot) {
	siz[x]=1,ms[x]=0;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(vis[y]||y==fa) continue;
		getsiz(y,x,tot);
		siz[x]+=siz[y];	
		ms[x]=max(ms[x],siz[y]);
	}
	ms[x]=max(ms[x],tot-siz[x]);
	if(ms[x]<ms[_rt]) _rt=x;
}
pii q[N];	vector<int>ans;
vector<int>rt;
int isp[N];
void precalc(int x,int fa,int col) {
	if(isp[x]) rt.push_back(col);
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa) continue;
		precalc(y,x,col);
	}
}
int res;
void dfs(int x,int fa,int tot) {
	ans.clear();rt.clear();
	int maxx=0;
	vis[x]=1;
	for(int i=1;i<=m;i++) {
		int u=q[i].fi,v=q[i].se;
		int dd=dis(u,x)+dis(v,x);
		if(dd>maxx) {
			maxx=dd;ans.clear();
			ans.push_back(u);ans.push_back(v);
		}else if(dd==maxx) {
			ans.push_back(u);ans.push_back(v);
		}
	}
	for(int y:ans) isp[y]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		precalc(y,x,y);
	}
	for(int y:ans) isp[y]=0;
	int tag=0;
	for(int i=1;i<rt.size();i++) {
		if(rt[i]!=rt[i-1]) tag=1;
	}	rt.clear();
	res=min(res,maxx);
	if(tag==1) return void();
//	cout<<rt.size()<<endl; 
	int y=rt[0];
	if(vis[y]) return ;
	int ttot=siz[x];
	if(siz[y]>siz[x]) ttot=tot-siz[x]; 
	_rt=0;
	getsiz(rt[0],x,ttot);
	dfs(_rt,x,ttot);
}
int main(){
	//fil();
	res=1e9;
	n=read(),m=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	};
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		q[i]=pii(u,v);
	} 
	dfs1(1,0);dfs2(1,1);
	ms[0]=1e9;
	dfs(1,0,n); 
	cout<<res<<endl;;
	return 0;
}

