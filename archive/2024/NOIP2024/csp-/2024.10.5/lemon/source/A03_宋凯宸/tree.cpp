#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+5;
int T,n,m,u,v,num=0,ans=0,bns=0;
int head[N],f[N],vis[N];
int tot[N];
struct Node{
	int u,v,id,w;
}b[2*N];
struct node{
	int from,to,w,id;
}edge[2*N];
void add(int u,int v,int w,int id){
	edge[++num].from=head[u];
	edge[num].to=v;	edge[num].w=w;	edge[num].id=id;
	head[u]=num;
	return ;
}
int cmp(Node a,Node b){
	return a.w<b.w;
}
int find(int x){
	return f[x]==x?x:f[x]=find(f[x]);
}
void dfs(int nw){
	vis[nw]=1;
	for(int i=head[nw];i;i=edge[i].from){
		if(!vis[edge[i].to]){
			bns+=edge[i].w;
			dfs(edge[i].to);
		}
	}
	return ;
}
int main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	scanf("%d",&T);
	while(T--){
		ans=0;
		memset(head,0,sizeof(head));
		num=0;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)f[i]=i;
		for(int i=1;i<=m;i++){
			scanf("%d%d",&b[i].u,&b[i].v);
			b[i].w=i,b[i].id=i;
		}
		for(int i=m;i>=1;i--){
			add(b[i].u,b[i].v,b[i].w,b[i].id);
			add(b[i].v,b[i].u,b[i].w,b[i].id);
		}
		for(int i=1;i<=m;i++){
			int fx=find(b[i].u),fy=find(b[i].v);
			if(fx==fy)continue;
			ans+=b[i].w;
			f[fx]=fy;
		}
		for(int i=1;i<=n;i++){
			bns=0;
			memset(vis,0,sizeof(vis));
			dfs(i);
			if(bns==ans)cout<<"1";
			else cout<<"0";
		}
		cout<<endl;
	}
	return 0;
}
