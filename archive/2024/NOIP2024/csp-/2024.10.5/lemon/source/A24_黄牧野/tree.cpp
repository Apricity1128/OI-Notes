#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int N=2e5+10,M=1e6+10;
int T,n,m;
int vis[N],fa[N];
bool ret,tong[M]; 
struct node{
	int to,nxt,w;
}edge[2*M];
struct node1{
	int y,w;
}edge1[2*M];
int head[N],cnt,cnt1;
bool cmp(node1 a,node1 b){
	return a.w<b.w;
}
int find(int x){
	if(x==fa[x]){
		return x;
	}
	return fa[x]=find(fa[x]);
}
void merge(int x,int y){
	int fx=find(x),fy=find(y);
	if(fx!=fy){
		fa[fx]=fy;
	}
}
void add(int x,int y,int w){
	++cnt;
	edge[cnt].to=y;
	edge[cnt].w=w;
	edge[cnt].nxt=head[x];
	head[x]=cnt;
}
void init(){
	for(int i=1;i<=n;i++){
		fa[i]=i;
	}
	cnt=0;
	memset(head,0,sizeof(head));
	memset(edge,0,sizeof(edge));
	memset(tong,0,sizeof(tong));
}
void dfs(int u){
	vis[u]=1;
	memset(edge1,0,sizeof(edge1));
	cnt1=0;
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].to,w=edge[i].w;
		edge1[++cnt1].y=v;
		edge1[cnt1].w=w;
	}
	sort(edge1+1,edge1+cnt1+1,cmp);
	for(int i=1;i<=cnt1;i++){
		if(ret){
			return ;
		}
		int v=edge1[i].y,w=edge1[i].w;
		if(!vis[v]){
			if(!tong[w]){
				ret=1;
				return ;
			}
			dfs(v);
		}
	}
}
int main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	scanf("%d",&T);
	while(T--){
		scanf("%d%d",&n,&m);
		init();
		for(int i=1;i<=m;i++){
			int x,y;
			scanf("%d%d",&x,&y);
			if(find(x)!=find(y)){
				merge(x,y);
				tong[i]=1;
			}
			add(x,y,i);
			add(y,x,i);
		}
		for(int i=1;i<=n;i++){
			ret=0;
			memset(vis,0,sizeof(vis));
			dfs(i);
			printf("%d",ret^1);
		}
		printf("\n");
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
