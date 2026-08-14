#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
char buf[1 << 20], *_now = buf, *_end = buf;
inline char _getchar() {
	return _now == _end && (_end = (_now = buf) + fread(buf, 1, 1 << 20, stdin), _now == _end) ? EOF : *_now++;
}
inline int read(){
	char c=_getchar();int h=0;
	while(c<'0'||c>'9') c=_getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=_getchar();
	return h;
}
void fil(){
//	freopen("ex_dating3.in","r",stdin);
//	freopen("array.out","w",stdout);
}
struct node{
	int v,w,typ;
};
const int N=2e5+500;
vector<int>ss[N];
vector<node>s[N];
int n,max1,max2,id1,id2;
int f[N],dep[N],siz[N],son[N],val[N];
void dfs1(int x,int fa){
	siz[x]=1;
	f[x]=fa;
	dep[x]=dep[fa]+1;
	int maxson=-1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		val[y]=val[x]+w;
		if(val[y]>=max1) {
			max1=val[y];
			id1=y;
		}
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>=maxson) {
			maxson=siz[y];
			son[x]=y;
		}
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
int lca(int x,int y){
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) {
			swap(x,y);
		}
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
int summ1,summ2;
int d,dis[N],tot1[N],tot2[N];
void dfs3(int x,int fa){
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		dis[y]=dis[x]+w;
		if(dis[y]>=max2) {
			max2=dis[y];
			id2=y;
		}
		dfs3(y,x);
	}
}
int calc(int x,int y) {
	return val[x]+val[y]-2*val[lca(x,y)];
}
int ans=0x3f3f3f3f;
void dfs4(int x,int fa,int sum1,int sum2){ //下，上 
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,typ=s[x][i].typ;
		if(y==fa) continue;
		dfs4(y,x,sum1+(typ==1),sum2+(typ==0));
	}
	
	int md=max(calc(x,id1),calc(x,id2));
	if(md<=d) {
		ans=min(ans,summ1-sum1+sum2);
	}
	
}
int main(){
	fil();
	n=read(),d=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w,1});
		s[v].push_back(node{u,w,0});
		ss[u].push_back(v);
	}
	dfs1(1,0);
	for(int i=1;i<=n;i++) {
		for(int j=0;j<ss[i].size();j++) {
			int y=ss[i][j];
			if(y==f[i]) summ2++; //向上 
			else summ1++; // 向下 
		}
	}
	dfs1(1,0);
	dfs2(1,1);
	dfs3(id1,0);
//	cout<<id2<<max2<<endl;
	dfs4(1,0,0,0);
	if(ans>=0x3f3f3f3f-100) puts("-1");
	else cout<<ans<<endl;
	return 0;
}
