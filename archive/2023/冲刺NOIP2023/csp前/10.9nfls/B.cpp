#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e5+500;
struct SEG{
	//区间取max，单点询问。
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1) 
	#define MID int mid=(l+r)>>1;
	int tree[N*4],tag[N*4];
	void push_up(int p) {
		tree[p]=max(tree[ls(p)],tree[rs(p)]);
		return ;		
	}
	void push_down(int p,int l,int r){
		tree[ls(p)]=max(tree[ls(p)],tag[p]);
		tree[rs(p)]=max(tree[rs(p)],tag[p]);
		tag[ls(p)]=max(tag[p],tag[ls(p)]);
		tag[rs(p)]=max(tag[rs(p)],tag[p]);
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k){
//		cout<<p<<"#"<<tree[p]<<endl;
		if(nl<=l&&r<=nr) {
			tag[p]=max(tag[p],k);
			tree[p]=max(tree[p],k);
			return ;
		}
		push_down(p,l,r);
		MID;
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int x){
		if(l==r) {
			return tree[p];
		}
		MID;
		push_down(p,l,r); 
		int ans=0;
		if(x<=mid) ans=max(ans,query(ls(p),l,mid,x));
		else ans=max(ans,query(rs(p),mid+1,r,x));
		return ans;
	}
}t;
int w[N],fa[N],dep[N],siz[N],dfn[N];
int cnt;
vector<int>s[N];
void dfs1(int x,int f){
	fa[x]=f;
	siz[x]=1;
	dep[x]=dep[f]+1;
	dfn[x]=++cnt;
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(y==f) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
	}
}
bool vis[N];
int main(){
	freopen("lca.in","r",stdin);
	freopen("lca.out","w",stdout);
	int n=read(),m=read();
	for(int i=1;i<=n;i++) w[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs1(1,0);
	char s[10];
//	cout<<dfn[3]<<"! "<<dfn[3]+siz[3]-1<<endl;
	for(int i=1;i<=m;i++) {	
		scanf("%s",s);
		int u=read();
		if(s[0]=='M') {
			int x=u,las=0;
			while(!vis[x]&&x) {
				if(las==0) {
					t.update(1,1,n,dfn[x],dfn[x]+siz[x]-1,w[x]);
				}else{
					t.update(1,1,n,dfn[x],dfn[las]-1,w[x]);
					t.update(1,1,n,dfn[las]+siz[las],dfn[x]+siz[x]-1,w[x]);	
				}
				las=x;
				vis[x]=1;
				if(vis[fa[x]]) {
					t.update(1,1,n,dfn[fa[x]],dfn[x]-1,w[fa[x]]);
					t.update(1,1,n,dfn[x]+siz[x],dfn[fa[x]]+siz[fa[x]]-1,w[fa[x]]);
				}
				x=fa[x];
			}
			if(vis[x]&&las==0) {
				t.update(1,1,n,dfn[x],dfn[x]+siz[x]-1,w[x]);
			}
		} 
		if(s[0]=='Q') {
			int ans=t.query(1,1,n,dfn[u]);
			if(ans==0) puts("-1");
			else printf("%d\n",ans);
		}
	}
	return 0;
}
/*
7 9
4 3 5 7 6 5 2
1 4
2 1
7 5
6 2
2 5
3 4
Query 1
Modify 2
Modify 3
Modify 4
Query 3
Modify 2
Modify 1
Modify 5
Query 6
*/

