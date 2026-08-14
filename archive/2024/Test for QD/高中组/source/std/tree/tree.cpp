#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1e5+500;
struct node{
	int id,val;
}a[N];
bool cmp(node a,node b) {
	return a.val<b.val;
}
int n,f[N],siz[N],maxx[N];int v[N];
void init() {
	for(int i=1;i<=n;i++) {
		f[i]=i;
		siz[i]=1;
		maxx[i]=v[i];
	}
}
int find(int x){
	if(f[x]==x) return x;
	else return f[x]=find(f[x]);
}
int ans=0;
void merge(int u,int v){
	int x=find(u),y=find(v);
	if(x==y) return ;
	if(siz[x]<siz[y]) swap(x,y);
	f[y]=x;
	siz[x]+=siz[y];
	ans+=(maxx[x]+maxx[y]);
	maxx[x]=max(maxx[x],maxx[y]);
	return ;
}
vector<int>s[N];
bool cmp2(int a,int b){
	return v[a]<v[b];
}
struct E{
	int u,v;
}edge[N];
bool cmp3(E a,E b) {
	if(v[a.v]==v[b.v]) return v[a.u]<v[b.u];
	return v[a.v]<v[b.v];
}
signed main(){
	fil();
	memset(v,0,sizeof v);
	memset(a,0,sizeof a);
	for(int i=1;i<N-10;i++) s[i].clear();
	memset(edge,0,sizeof edge);
	ans=0;
	n=read();
	for(int i=1;i<=n;i++) a[i]=node{i,read()},v[i]=a[i].val;//val[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),vv=read();
		s[u].push_back(vv);
		s[vv].push_back(u);
		if(v[u]>v[vv]) swap(u,vv);
		edge[i]=E{u,vv};
	}
	init();
	sort(edge+1,edge+n,cmp3);
	for(int i=1;i<n;i++) {
		int x=edge[i].u,y=edge[i].v;
		merge(x,y);
	}
	cout<<ans<<endl;
	return 0;
}
