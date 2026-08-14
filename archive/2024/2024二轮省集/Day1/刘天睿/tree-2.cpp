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
	freopen("tree1.in","r",stdin);
//	freopen("tree.out","w",stdout);
}
const int N=1e5+500;
struct node{
	int id,val;
}a[N];
bool cmp(node a,node b) {
	return a.val>b.val;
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
struct E{
	int v,w;
};
vector<E>s[N];
bool cmp2(int a,int b){
	return v[a]<v[b];
}
int dfs(int x,int fa){
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa||!w) continue;
		ans=max(ans,f[x])
	}
}

signed main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=node{i,read()},v[i]=a[i].val;//val[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(E{v,1});
		s[v].push_back(E{u,1});
	}
	init();
	sort(a+1,a+1+n,cmp);
	for(int i=1;i<=n;i++) {
		int x=a[i].id;
		cout<<x<<endl;
		sort(s[x].begin(),s[x].end(),cmp2); 
		for(int j=0;j<s[x].size();j++) {
			int y=s[x][j];
			merge(x,y);
//			cout<<y<<" ";
		}
		cout<<ans<<endl;
	}
	cout<<ans;
	return 0;
}
/*
592176060
394602785
879955998
980624965
565337171
301414442
116837085
*/

