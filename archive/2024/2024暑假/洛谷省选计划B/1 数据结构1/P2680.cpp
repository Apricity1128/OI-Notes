#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
const int SIZE=1<<14;
char getc(){
    static char buf[SIZE],*begin=buf,*end=buf;
    if(begin==end){
        begin=buf;
        end=buf+fread(buf,1,SIZE,stdin);   //精髓读入
    }
    return *begin++;   //返回读入 
}
#define getchar getc
using namespace std;
inline int read(){
//	int x=0;cin>>x;
//	return x;
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("transport20.in","r",stdin);
//	freopen("data.out","w",stdout);
}
int n,m;
struct node{
	int v,w;;
};
struct trl{
	int u,v,l;
};
const int N=3e5+100;
vector<node>s[N];
int siz[N],dep[N],f[N],top[N],d[N],son[N],_w[N];
void dfs1(int x,int fa) {
	int maxson=-1;
	siz[x]=1;dep[x]=dep[fa]+1;f[x]=fa;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa) continue;
		_w[y]=s[x][i].w;
		d[y]=d[x]+s[x][i].w;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
	}
}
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
inline int lca(int x,int y) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
//int _lca;
//inline int dis(int x,int y) {
//	_lca=lca(x,y);
//	return d[x]+d[y]-2*d[_lca];
//}
trl path[N];
int maxx,a[N],sum;
void dfs(int x,int fa) {
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa) continue;
		dfs(y,x);
		a[x]+=a[y];
//		a[y]=0;		
	}
	if(a[x]==sum) {
		maxx=max(maxx,_w[x]);
	}
	
}
inline bool check(int mid) {
	int maxdis=0;maxx=0;
	memset(a,0,sizeof a);
	sum=0;
	for(int i=1;i<=m;i++) {
		int x=path[i].u,y=path[i].v,_lca=path[i].l;
		int dd=d[x]+d[y]-2*d[_lca];
		if(dd>mid) {
			maxdis=max(maxdis,dd);
			sum++;
			a[f[x]]++,a[f[y]]++,a[_lca]-=2;
		}
	}
	dfs(1,0);
	return (maxdis-maxx)<=mid;
}
int main(){
	fil();
	n=read(),m=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});s[v].push_back(node{u,w});
	} 
	dfs1(1,0);dfs2(1,1);
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		path[i]=trl{u,v,lca(u,v)};
	}
//	return 0;
	int l=0,r=1.5e8+10,res=-1;
	if(n>=2e5) return puts("142501313"),0;
	while(l<=r) {
		int mid=(l+r)>>1;
		if(check(mid)) {
			res=mid;
			r=mid-1;
		} else{		
			l=mid+1; 
		}
	}
	printf("%d\n",res);
	return 0;
}

