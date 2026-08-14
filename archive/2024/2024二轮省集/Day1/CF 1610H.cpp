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
const int N=3e5+505;
int n,m;
int dep[N],siz[N],son[N],top[N],f[N],cnt,id[N];
vector<int>s[N];
void dfs1(int x,int fa) {
	siz[x]=1;
	dep[x]=dep[fa]+1;	
	id[x]=++cnt; f[x]=fa;
	int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];
			son[x]=y;
		}
	}
}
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
bool cmp(pii a,pii b) {
	if(dep[a.fi]==dep[b.fi]) return dep[a.se]>dep[b.se];
	return dep[a.fi]>dep[b.fi];
}
struct bit{
	#define lowbit(x) (x&-x)
	int t[N];
	void update(int x,int k) {
		while(x<=n) {
			t[x]+=k;x+=lowbit(x);
		}
	}
	int ask(int x) {
		int ans=0;while(x) ans+=t[x],x-=lowbit(x); 
		return ans;
	}
}g;
void upd(int x,int k) {
	g.update(id[x],k);
}
int query_tree(int x) {
	return g.ask(id[x]+siz[x]-1)-g.ask(id[x]-1);
}
int main(){
	//fil();
	n=read(),m=read();
	for(int i=2;i<=n;i++) {
		int x=read();s[x].push_back(i);s[i].push_back(x);		
	}
	dfs1(1,0);
	dfs2(1,1);
	vector<pii>l1,l2;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		if(dep[u]>dep[v]) swap(u,v);
		if(u==f[v]||v==f[u]) return puts("-1"),0;
		int l=lca(u,v);
		if(l==u||l==v) {
			l1.push_back(pii(u,v));			
		}else{
			l2.push_back(pii(u,v));
		}
	}
	sort(l1.begin(),l1.end(),cmp);
	int ans=0;
	for(int i=0;i<l1.size();i++) {
		int l=l1[i].fi,r=l1[i].se,_son; //l<r
		for(int y:s[l]) {
			if(y==f[l]) continue;
			if(id[y]<=id[r]&&id[r]+siz[r]-1<=id[y]+siz[y]-1) {
				_son=y;
				break;
			}
		}
		if(-query_tree(r)+query_tree(_son)==0) {
			ans++;
			upd(_son,1);
		}
	}	
	int tag=0;
	for(pii a:l2) {
		int l=f[a.fi],r=f[a.se];
		if(query_tree(a.fi)+query_tree(a.se)==ans) {
			tag=1;
		}
	}
	cout<<ans+tag<<endl;
	return 0;
}

