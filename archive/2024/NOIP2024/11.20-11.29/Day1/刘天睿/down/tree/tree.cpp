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
	freopen("1.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=5e5+500;
int deg[N];vector<int>s[N],vec;
int id[N],tot;
vector<pii>ans;set<int>st;
void dfs(int x,int fa) {
	siz[x]=(deg[x]==1);
	id[x]=++tot;dfn[tot]=x;
	if(deg[x]==1) {
		st.insert(id[x]);
	}
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		g[x].push_back(y);
		siz[x]+=siz[y];
	}
}
#define lowbit(x) (x&-x)
void upd(int x,int k) {
	while(x<=n) t[x]+=k,x+=lowbit(x);
}
int qry(int l,int r) {
	int ans=0;l--;
	while(r) ans+=t[r],r-=lowbit(r);
	while(l) ans-=t[l],l-=lowbit(l);
	return ans;
}
int lca(int u,int v) {
	if(dep[u]<dep[v]) swap(u,v);
	int x=dep[u]-dep[v];
	for(int i=19;i>=0;i--) {
		if(x>=(1<<i)) x-=(1<<i),u=fa[u][i];
	}
}
void era(int y1,int y2) {
	st.erase(y1);st.erase(y2);
	int t1=dfn[y1],t2=dfn[y2];
	while(t1!=t2) {
		if(dep[t1]<dep[t2]) swap()
	}
	ans.push_back(pii(dfn[y1],dfn[y2]));
}
void dfs2(int x,int fa) {
	if(deg[x]==1) return ;
	if(!ok[x]) {
		int y1=*st.lower_bound(id[x]);
		int y2=*st.lower_bound(id[x]+siz[x]);
		ers(y1,y2);
		ok[x]=1;
	}
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs2(y,x);
	}
}
void era(int y1,int y2) {
	upd(id[y1],-1);upd(id[y2],-1);
	int p1=*st.lower_bound(id[y1]);
	int p2=*st.lower_bound(id[y2]);
	
}
void dfs2(int x,int fa) {
	if(g[x].size()%2==1) {
		for(int i=0;i<g[x].size()-1;i+=2) {
			int y1=g[x][i],y2=g[x][i+1];
			era(y1,y2);
		}
		int y=g[x][g[x].size()-1];
		if(siz[g[x][0]]==0) {
			siz[g[x][0]]
		}
		era(g[x][0],y);
		
	}
	int j=i+1;
	for(int i=0;i<g[x].size();) {
		int y1=g[x][i],y2=g[x][j];
		while(siz[y1]>0&&siz[y2]>0) {
			if(siz[y1]==0)
		}
	}
	for(int y:g[x]) {
		if(y==fa) continue;
		dfs2(y,x);
		
	}
}
signed main(){
	fil();
	int n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
		deg[u]++,deg[v]++;
	}
	int sum=0,rt=1;
	for(int i=1;i<=n;i++){
		if(deg[i]==1) {
			vec.push_back(i);
		}else{
			rt=i;
		}
	}
	dfs(rt,0);
	for(int i=1;i<=n;i++) sort(g[i].begin(),g[i].end(),[](int x,int y){
		return siz[x]>siz[y];
	});
	sort(vec.begin(),vec.end(),[](int x ,int y) {
		return id[x]<id[y];
	});
	dfs2(rt,0);
	if(vec.size()%2==1) {
		int ed=vec.size()-1;
		for(int i=1;i<ed;i++) {
			ans.push_back(pii(vec[i],vec[ed]));
			ed--;
		}
		ans.push_back(pii(vec[0],vec[vec.size()-1]));
	}else{
		int ed=vec.size()-1;
		for(int i=0;i<ed;i++) {
			ans.push_back(pii(vec[i],vec[ed]));
			ed--;
		}
	}
	cout<<ans.size()<<"\n";
	for(auto x:ans) {
		cout<<x.fi<<" "<<x.se<<"\n";
	}
	return 0;
}


