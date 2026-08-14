#include <bits/stdc++.h>
#define ll long long
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
inline int read(){
	char c=getchar();int h=0;
	while(c<'0'||c>'9') c=getchar();
	while(c>='0'&&c<='9') h=(h<<1ll)+(h<<3ll)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("tree5.in","r",stdin);
//	freopen("array.out","w",stdout);
}
const int N=1e6+100;
struct edge{
	int to,w,nxt;
}e[N*2];
int head[N],tott=1;
inline void add(int u,int v,int w){
	e[++tott].to=v,e[tott].w=w;
	e[tott].nxt=head[u];head[u]=tott;
}
int max1,id1,max2,id2;
int d1[N],d2[N],d3[N];
void dfs1(int x,int fa){
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].to;
		if(y==fa) continue;
		d1[y]=d1[x]+e[i].w;
		if(d1[y]>max1) {
			max1=d1[y];
			id1=y;
		}
		dfs1(y,x);
	}
}
struct E{
	int u,v,w;
}ed[N*3];
int cnt;
void dfs2(int x,int fa) {
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].to;
		if(y==fa) continue;
		d2[y]=d2[x]+e[i].w;
		if(d2[y]>max2) {
			max2=d2[y];
			id2=y;
		}
		ed[++cnt]=E{id1,y,d2[y]};
		dfs2(y,x);
	}
}
void dfs3(int x,int fa) {
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].to;
		if(y==fa) continue;
		d3[y]=d3[x]+e[i].w;
		ed[++cnt]=E{id2,y,d3[y]};
		dfs3(y,x);
	}
}
bool cmp(E a,E b){
	return a.w>b.w;
}
int siz[N],f[N];
int find(int x){
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
signed main(){
// 	fil();
	int n=read();
	ll tot=0;
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		ll w=read();
		add(u,v,w);
		add(v,u,w);
		tot+=w;
	}
	printf("%lld ",tot);
	dfs1(1,0);
	dfs2(id1,0);
	dfs3(id2,0);
	sort(ed+1,ed+1+cnt,cmp);
	for(int i=1;i<=n;i++) {
		f[i]=i,siz[i]=1;
	}
	ll ans=0;
	int mm=0;
	for(int i=1;i<=cnt;i++) {
		int x=ed[i].u,y=ed[i].v,w=ed[i].w;
		int u=find(x),v=find(y);
		if(u==v) continue;
		if(siz[u]<siz[v]) swap(u,v);
		f[v]=u;
		siz[u]+=siz[v]; 
		ans+=w;
		mm++;
		if(mm==n-1) break;
	}
	printf("%lld\n",ans);
	return 0;
}
