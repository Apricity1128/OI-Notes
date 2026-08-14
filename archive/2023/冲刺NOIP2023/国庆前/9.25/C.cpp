#include <bits/stdc++.h>
using namespace std;
const int N = 2000005,INF=0x3f3f3f3f; 
int head[N],ver[N],edge[N],Next[N],n,m,tot;
bool vis[N];
int dist[N];
void add(int x,int y,int z){
	ver[++tot]=y;
	edge[tot]=z;
	Next[tot]=head[x];
	head[x]=tot;
}
struct node{
	int v,step;
};queue <node> Q;
void SPFA(int root){
	memset(dist,0x3f,sizeof(dist));
	memset(vis,0,sizeof(vis));
	dist[root]=0;
	vis[root]=1;
	Q.push(node{root,0});
	while(!Q.empty()){
		int x=Q.front().v,step=Q.front().step;
		Q.pop();	
		if(step==S) return ;
		vis[x]=0;
		for(int i=head[x];~i;i=Next[i]){
			int y=ver[i],z=edge[i];
			if(dist[y]>dist[x]+z){
				dist[y]=dist[x]+z;
				if(!vis[y]){
					Q.push(node{y,step+1});
					vis[y]=1;
				}
			}
		}
	}
}
int main(){
	int n,m,root;
	memset(head,-1,sizeof(head));
	tot=-1;
	cin>>n>>m>>root;
	for(int i=1;i<=m;i++){
		int x,y,z;
		cin>>x>>y>>z;
		add(x,y,-z);
	}
	SPFA(root);
	
	return 0;
}
