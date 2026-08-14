#include<iostream>
#include<cstring>
#include<cstdio>
#include<vector>
#include<algorithm>
using namespace std;
const int N=1e6;
const int M=2e5;
int T,n,m,ans,anss,vis[M],flag;
struct node{
	int u,v,w;
}a[N];
struct edge{
	int v,w;
};
vector<edge> e[M];
int f[M];
int cmp(node a,node b){
	return a.w<b.w;
}
int Find(int x){
	if(f[x]==x){
		return x;
	}
	return f[x]=Find(f[x]);
}
void kru(){
	sort(a+1,a+1+m,cmp);
	for(int i=1;i<=m;i++){
		int uu=Find(a[i].u),vv=Find(a[i].v);
		if(uu!=vv){
			f[uu]=vv;
			ans+=a[i].w;
		}
	}
}
void dfs(int u){
	vis[u]=1;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i].v;
		int w=e[u][i].w;
		if(!vis[v]){
			anss+=w;
			dfs(v);		
		}
	}
}
void MST(int u){
	for(int i=1;i<=n;i++){
		vis[i]=0;
	}
	anss=0;
	dfs(u);
}
int main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	cin>>T;
	while(T--){
		cin>>n>>m;
		memset(a,0,sizeof a);
		memset(f,0,sizeof f);
		for(int i=1;i<=n;i++){
			f[i]=i;
		}
		for(int i=1;i<=n;i++){
			e[i].clear();
		}
		for(int i=1;i<=m;i++){
			cin>>a[i].u>>a[i].v;
			a[i].w=i;
			e[a[i].u].push_back((edge){a[i].v,i});
			e[a[i].v].push_back((edge){a[i].u,i});
		}
		ans=0;
		kru();
		for(int i=1;i<=n;i++){
			flag=0;
			MST(i);
			if(anss==ans){
				cout<<1;	
			}
			else{
				cout<<0;
			}
		}
		cout<<endl;
	}
	return 0;
}
