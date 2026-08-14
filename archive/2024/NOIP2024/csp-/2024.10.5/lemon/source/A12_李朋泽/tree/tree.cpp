#include<iostream>
#include<cstdio>
#include<map>
#include<cstring>
#include<algorithm>
#include<set>
#include<vector>
#define mk make_pair
#define re register
#define ll long long 
using namespace std;
int t,n,m;
int maxw;
ll ans;
struct node{
	int x,y,w;
};
struct ed{
	int v,w;
};
vector<ed> g[200005];
node e[1000005];
int tot;
bool vis[200005];
int fa[200005];
ll sum=0;
bool f=1;
int find(int x){
	if(fa[x]==x) return x;
	return fa[x]=find(fa[x]);
}
bool cmp1(node a,node b){
	return a.w<b.w;
}
bool cmp2(ed a,ed b){
	return a.w<b.w;
}
void dfs(int u){
	vis[u]=1;
	int k=g[u].size();
	for(int i=0;i<k;++i){
		int v=g[u][i].v;
		int w=g[u][i].w;
		if(!vis[v]){
	    sum+=g[u][i].w;
	    if(sum>ans) return;
			dfs(v);
		}
	}
}
void findMST(int u){
	memset(vis,0,sizeof vis);
	dfs(u);
}
void dfs2(int u){
	vis[u]=1;
	int k=g[u].size();
	for(int i=0;i<k;++i){
		int v=g[u][i].v;
		int w=g[u][i].w;
		if(!vis[v]){
	    if(g[u][i].w==maxw){
	    	f=0;
	    	return;
		}
			dfs2(v);
			if(!f) return;
		}
	}
}
void findMST2(int u){
	memset(vis,0,sizeof vis);
	dfs(u);
}
int main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
   scanf("%d",&t);
   while(t--){
   	tot=0;
   	f=1;
   	scanf("%d%d",&n,&m);
   	for(int i=1;i<=n;++i) fa[i]=i,g[i].clear();
   	for(int i=1;i<=m;++i){
   		int x,y;
   		scanf("%d%d",&x,&y);
   		e[++tot]={x,y,i};
   		g[x].push_back({y,i});
   		g[y].push_back({x,i});
	   }
	   sort(e+1,e+1+tot,cmp1);
	   maxw=e[tot].w;
	   ans=0;
	   for(int i=1;i<=tot;++i){
	   	int u=e[i].x;
	   	int v=e[i].y;
	   	int fu=find(u);
	   	int fv=find(v);
	   	if(fu!=fv){
	   		fa[fv]=fu;
	   		ans+=e[i].w;
		   }
	   }
	   for(int i=1;i<=n;++i){
	   	sort(g[i].begin(),g[i].end(),cmp2);
	   }
       if(n!=m){
       		for(int i=1;i<=n;++i){
		sum=0;
		findMST(i);
     if(sum==ans) putchar('1');
     else putchar('0');
}
	}
	else {
			for(int i=1;i<=n;++i){
		sum=0;
		findMST2(i);
     if(f) putchar('1');
     else putchar('0');
}
	}
   puts("");
   }
	return 0;
} 

