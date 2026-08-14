#include<bits/stdc++.h>
using namespace std;
int t,n,m,x,y;
struct stu{
	int v,w;
}; 
vector<stu> a[200005];
bool vis[200005];
void dfs(int x){
	vis[x]=1;
	for(int i=0;i<a[x].size();i++){
		int y=a[x][i].v,z=a[x][i].w;
		
	}
}
void findMSt(int x){
	memset(vis,0,sizeof(vis));
	dfs(x);
}
int main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	cin>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=m;i++){
			cin>>x>>y;
			a[x].push_back({y,i});
			a[y].push_back({x,i});
		} 
		
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
