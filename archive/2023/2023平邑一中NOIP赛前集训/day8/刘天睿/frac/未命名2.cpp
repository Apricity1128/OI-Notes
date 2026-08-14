#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("kitty.in","r",stdin);
	freopen("kitty.out","w",stdout);
}
const int N=2e5+200;
struct dsu{
	int f[N],siz[N];
	void init(){
		for(int i=1;i<=N-100;i++) f[i]=i,siz[i]=1;
	}
	int find(int x){
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
	void merge(int a,int b){
		int u=find(a),v=find(b);
		if(u==v) return ;
		if(siz[u]>siz[v]) swap(u,v);
		f[u]=v;
		siz[v]+=siz[u];
		return ;
	}
}d;
struct node{
	int id,val;
}du[N];
bool cmp(node a,node b){
	return a.val<b.val;
}
vector<int>s[N];
set<int>ss[N];
int vis[N];
int main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) du[i].id=i;
	d.init();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
		ss[u].insert(v),ss[v].insert(u);
		du[u].val++,du[v].val++;
	}
	sort(du+1,du+1+n,cmp);
	int x=du[1].id;
//	cout<<x<<endl;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i]; //the count of y :O(m/n)
		for(int j=1;j<=n;j++) {
			if(y==j||x==j) continue;
			if(ss[y].find(j)==ss[y].end()) {
				d.merge(j,y);
			}
		} 
		vis[y]=1;
	}
	for(int i=1;i<=n;i++) {
		if(vis[i]==0) d.merge(x,i);
	}
	vector<int>v;
	int cnt=0;
	for(int i=1;i<=n;i++) {
		if(d.f[i]==i) {
			cnt++;
			v.push_back(d.siz[i]);
		}
	}
	cout<<cnt<<endl;
	sort(v.begin(),v.end());
	for(int i=0;i<v.size();i++) printf("%d ",v[i]);	
	return 0;
}

