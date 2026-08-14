#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("soong.in","r",stdin);
	freopen("soong.out","w",stdout);
}
const int N=3e5+5;
int siz[N],dep[N],f[N];
vector<int>s[N];
int son[N];
void dfs1(int x,int fa) {
	siz[x]=1;
	dep[x]=dep[fa]+1;
	f[x]=fa;
	int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
		if(siz[y]>maxson) {
			son[x]=y;
			maxson=siz[y];
		}
		siz[x]+=siz[y];
	}
}
int top[N];
void dfs2(int x,int topf) {
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int y:s[x]) {
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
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
int n,m,q;
struct node{
	int u,v,id;
}L[N],ask[N];
bool cmp(node a,node b) {
	return a.v>b.v;
}
struct bit{
	#define lowbit(x) (x&-x)
	int t[N];
	void update(int x,int k) {
		while(x<=n) {
			t[x]+=k;
			x+=lowbit(x);
		} 
	}
	int ask(int x) {
		int res=0;
		while(x) {
			res+=t[x];
			x-=lowbit(x);
		}
		return res;
	}
	int query(int l,int r) {
		return ask(r)-ask(l-1); 
	}
}t1,t2;
int ans[N];
void work1() {	
	for(int i=1;i<=q;i++) {
		int u=read(),v=read();
		if(u>v) swap(u,v);
		ask[i]=node{u,v,i};
	} 
	sort(ask+1,ask+1+q,cmp);
	sort(L+1,L+1+m,cmp);
	int j=1;
	for(int i=1;i<=m;i++) {
		t1.update(L[i].v,L[i].id);
	}
	for(int i=1;i<=q;i++) {
		int l=ask[i].u,r=ask[i].v,id=ask[i].id;
		while(L[j].v>r&&j<=m) {
			t2.update(L[j].u,L[j].id);
			j++;
		}
		ans[id]=t1.query(l,r)+t2.query(l,r);
	}
	for(int i=1;i<=q;i++) {
		printf("%lld\n",ans[i]);
	}
}
int sum[N],a[N];
void dfs3(int x,int fa) {
	sum[x]=a[x]+sum[fa];
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs3(y,x);
	}
}
void work2() {
	for(int i=1;i<=m;i++) {
		a[L[i].u]=L[i].id;
	}
	dfs3(1,0);
	for(int i=1;i<=q;i++) {
		int u=read(),v=read();
		printf("%lld\n",sum[u]+sum[v]-sum[lca(u,v)]-sum[f[lca(u,v)]]);
	}
}
int dis(int x,int y) {
	int ll=lca(x,y);
	return dep[x]+dep[y]-dep[lca(x,y)]*2;
}
signed main() {
	fil();
	n=read(),m=read(),q=read();	
	bool tagl=1,tagd=1;
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
		if(u<v) swap(u,v);
		if(u!=v+1) tagl=0;
	}
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();if(u!=v) tagd=0;
		if(u>v) swap(u,v);
		L[i]=node{u,v,w}; 
	}
	dfs1(1,0);
	dfs2(1,1);
	if(tagl) {
		work1();return 0;
	}
	if(tagd) {
		work2();return 0;
	}
	for(int i=1;i<=q;i++) {
		int u=read(),v=read(),sum=0;
		for(int i=1;i<=m;i++) {
			int l=L[i].u,r=L[i].v,w=L[i].id;
			if(dis(u,v)+dis(l,r)==dis(u,r)+dis(v,l)||dis(u,v)+dis(l,r)==dis(u,l)+dis(v,r)) {
				sum+=w;
			}
		}
		printf("%lld\n",sum);
	}
	return 0;
}
