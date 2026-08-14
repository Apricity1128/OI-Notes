#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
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
const int N=5050;
int siz[N],top[N],f[N],dfn[N],id[N],son[N],dep[N];
struct node{
	int v,w;
};
vector<node>s[N];
int d[N];
void dfs(int x,int fa) {
	siz[x]=1;
	f[x]=fa;dep[x]=dep[fa]+1;
	int maxson=-1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		d[y]=d[x]+w;
		dfs(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
	}
} 
int cnt;
void dfs2(int x,int topf) {
	dfn[++cnt]=x;
	id[x]=cnt;
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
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
bool inT(int x,int y) {
	if(id[y]<=id[x]+siz[x]-1&&id[y]>=id[x]) return 1;
	return 0;
}
int t[N*4];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid (l+r>>1)
void build(int p,int l,int r) {
	t[p]=0;
	if(l==r) return ;
	build(ls(p),l,mid);build(rs(p),mid+1,r);
}
void update(int p,int l,int r,int x,int k) {
	if(l==r) return t[p]=k,void();
	if(x<=mid) update(ls(p),l,mid,x,k);
	else update(rs(p),mid+1,r,x,k);
	t[p]=max(t[ls(p)],t[rs(p)]);
}
int query(int p,int l,int r,int nl,int nr) {
	if(nl>nr) return 0;
	if(nl<=l&&r<=nr) return t[p];
	int ans=0;
	if(nl<=mid) ans=max(ans,query(ls(p),l,mid,nl,nr));
	if(mid<nr) ans=max(ans,query(rs(p),mid+1,r,nl,nr));
	return ans;
}
int d2[N];
int n,q;
void work1() {
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	dfs(1,0);
	dfs2(1,1);
	for(int i=1;i<=q;i++) {
		int u=read(),v=read(),A=read(),B=read();
		queue<int>q;
		q.push(v);
		memset(d2,0x3f,sizeof d2);
		d2[v]=0;
		build(1,1,n);
		int ans=0;	
		while(!q.empty()) {
			int x=q.front();q.pop();
			for(int j=0;j<s[x].size();j++) {
				int y=s[x][j].v,w=s[x][j].w;			
				if(d2[y]>d2[x]+w) {
					d2[y]=d2[x]+w;
					update(1,1,n,id[y],d2[y]);
					q.push(y);
				}
			}
		}
		for(int uu=1;uu<=n;uu++) {
			int L=lca(u,uu);
			if(inT(v,uu)&&!inT(v,L))  continue;
			int l1=(d[u]+d[uu]-2*d[L])*A;
			int l2=max(query(1,1,n,1,id[L]-1),query(1,1,n,id[L]+siz[L],n))*B;
			ans=max(ans,l1+l2);
		}
		cout<<ans<<endl;
	}
}
int main(){
	n=read(),q=read();
	if(n<=5090) work1();
 	//fil();
	return 0;
}

