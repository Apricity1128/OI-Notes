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
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
int n,m;
const int N=2e5+50;
struct node{
	int v,w;
};
vector<node>s[N];
struct edge{
	int u,v,w;
};
edge e[N*5];
namespace sub1{
	const int N=5050;
	int vis[N],ans=0;
	void dfs(int x) {
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(!vis[y]) {
				ans+=w;dfs(y);
			}
		}
	}
	int f[N],siz[N];
	void init() {
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=1;
	}
	int find(int x) {
		if(x==f[x]) return x;
		return f[x]=find(f[x]);
	}
	void work() {
		int sum=0;
		init();
		sort(e+1,e+1+m,[](edge a,edge b) {
			return a.w<b.w;
		});
		for(int i=1;i<=m;i++) {
			int u=e[i].u,v=e[i].v,w=e[i].w;
			int x=find(u),y=find(v);
			if(x==y) continue;
			if(siz[x]<siz[y]) swap(x,y);
			f[x]=y;siz[y]+=siz[x];
			sum+=w;
		}
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) vis[j]=0;
			ans=0;
			dfs(i);
			if(ans==sum) cout<<1;
			else cout<<0;
		}
		cout<<"\n";
	}
}
void work() {
	n=read(),m=read();
	for(int i=1;i<=n;i++) s[i].clear();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=i;
		s[u].push_back(node{v,w});s[v].push_back(node{u,w});
		e[i]=edge{u,v,w};
	}	
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end(),[](node a,node b){
			return a.w<b.w;
		});
	}
	sub1::work();
}
int main(){
	fil();
	int T=read();
	while(T--) {
		work();
	} 
	return 0;
}


