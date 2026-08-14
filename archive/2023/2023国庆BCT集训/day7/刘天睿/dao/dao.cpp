#include <bits/stdc++.h>
#define int long long 
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("dao.in","r",stdin);
	freopen("dao.out","w",stdout);
}
const int N=1e6+100;
int dep[N],dis[N],maxdep,id1;
struct node{
	int v,w;
};
vector<node>s[N];
void dfs1(int x,int fa){
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa) continue;
		dep[y]=dep[x]+s[x][i].w;
		if(dep[y]>maxdep){
			maxdep=dep[y];
			id1=y;
		}
		dfs1(y,x);
	}
}
void dfs2(int x,int fa) {
//	cout<<x<<" "<<dis[x]<<endl;
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i].v;
		if(y==fa) continue;
		dis[y]=dis[x]+s[x][i].w;
		dfs2(y,x);
	}
}
signed main(){
	fil();
	int n=read();
	int res=0;
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),z=read();
		s[u].push_back(node{v,z});
		s[v].push_back(node{u,z});
		res+=z;
	}
	dfs1(1,0);
	dfs2(id1,0);
	int id2=0,maxx=0;
	for(int i=1;i<=n;i++) {
		if(dis[i]>=maxx) {
			maxx=dis[i];
			id2=i;
		}
	}
	printf("%lld",res*2ll-maxx);
	return 0;
}

