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
//	freopen("data.out","w",stdout);
}
int n,m;
const int N=1e6+5;
struct bit{
	#define lowbit(x) (x&-x)
	int t[N];
	void add(int x,int k) {
		while(x<=n) t[x]+=k,x+=lowbit(x);
		return ;
 	}
 	int qry(int x) {
 		int ans=0;
 		while(x) ans+=t[x],x-=lowbit(x);
 		return ans;
	}
	int query(int l,int r){
		return qry(r)-qry(l-1);
	}
}t1,t2;
int id[N],siz[N],dfn[N],maxid[N],cnt,son[N],top[N],dep[N];
vector<int>s[N];
void dfs(int x,int fa) {
	siz[x]=1;
	dep[x]=dep[fa]+1;
	dfn[cnt]=x;
	int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];
			son[x]=y;
		}
	}
}
int f[N],w[N],P;

void dfs2(int x,int topf) {
	id[x]=++cnt,top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int y:s[x]) {
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);	
	}
}
int lca(int u,int v) {
	while(top[u]!=top[v]) {
		if(dep[top[u]]<dep[top[v]]) swap(u,v);
		u=f[top[u]];
	}
	if(dep[u]>dep[v]) swap(u,v);
	return u;
}
int query(int u,int v) {
	int ans=0;
	while(top[u]!=top[v]) {
		if(dep[top[u]]<dep[top[v]]) swap(u,v);
		ans+=t1.query(id[top[u]],id[u]); /**/
		u=f[top[u]];
	}
	if(dep[u]>dep[v]) swap(u,v);
	if(u==v) return ans;
	ans+=t1.query(id[u]+1,id[v]);
	return ans;
}
int query2(int u,int v) {
	int ans=0;
	while(top[u]!=top[v]) {
		if(dep[top[u]]<dep[top[v]]) swap(u,v);
		ans+=t2.query(id[top[u]],id[u]);
		u=f[top[u]];
	}
	if(dep[u]>dep[v]) swap(u,v);
	if(u==v) return ans;
	ans+=t2.query(id[u]+1,id[v]);
	return ans;
}

void work() {
	n=read(),P=read();
	for(int i=0;i<=n;i++) {
		f[i]=w[i]=siz[i]=id[i]=f[i]=dep[i]=dfn[i]=id[i]=son[i]=top[i]=0;
		t1.t[i]=t2.t[i]=0;
		s[i].clear();
		cnt=0;
	}
	for(int i=2;i<=n;i++) {
		f[i]=read();
		s[f[i]].push_back(i); 
	}
	dfs(1,0);dfs2(1,1);
	int ans=n*P,sumw=0,cnt=n;
	for(int i=1;i<n;i++) {
		int x=read(),w=read();
		int y=x-1;
		int xx=x+siz[x]-1;
		int yy=xx+1;
		t2.add(id[x],1);
		if(yy>n) yy=1;
		int _lca=lca(xx,yy);
		if(query2(x,y)==dep[x]+dep[y]-dep[lca(x,y)]*2) {
			cnt--;
			ans-=(P-(sumw-query(x,y)));
			ans+=query(x,y)+w;
			ans-=(cnt-1)*w;
			if(query2(xx,yy)==dep[xx]+dep[yy]-dep[_lca]*2 ) {
			cout<<"change"<<endl;
			cnt--;
			ans-=(P-(sumw-query(xx,yy)));
			ans+=query(xx,yy)+w;
			ans-=(cnt-1)*w;
		}
		}else{
			if(query2(xx,yy)==dep[xx]+dep[yy]-dep[_lca]*2 ) {
				cout<<"change"<<endl;
				cnt--;
				ans-=(P-(sumw-query(xx,yy)));
				ans+=query(xx,yy)+w;
				ans-=(cnt-1)*w;
			}
			ans-=(cnt-1)*w;
		}
	
		
		sumw+=w;
		t1.add(id[x],w);
		cout<<ans<<"\n";
	}
	cout<<"\n";
}
signed main(){
	fil();
	int t=read();
	while(t--) work(); 
	return 0;
}

