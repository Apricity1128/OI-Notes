#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=2e5+50;
int n,m,k;
struct node{
	int v,w;
	bool operator < (node a) const{
		return w>a.w;
	} 
};
vector<node>s[N];
int d[N],vis[N];
priority_queue<node>q; 
void dij(int st) {
	for(int i=0;i<=n+100;i++) d[i]=1e15,vis[i]=0;
	while(!q.empty()) q.pop();
	q.push(node{st,0});
	d[st]=0;
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;q.push(node{y,d[y]});
			}
		}
	}
}
struct edge{
	int u,v,w;
}G[N];
signed main(){
	//fil();
	n=read(),m=read(),k=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		G[i]=edge{u,v,w};
	} 
	int ans=1e15;
//	dij(1);cout<<d[n]<<endl;
	for(int i=0;i<=m;i++) {
		for(int j=1;j<=n;j++) s[j].clear();
		for(int j=1;j<=m;j++) {
			int u=G[j].u,v=G[j].v,w=G[j].w;
			s[u].push_back(node{v,max(0ll,w-G[i].w)});
			s[v].push_back(node{u,max(0ll,w-G[i].w)});
		}
		dij(1);
		ans=min(ans,d[n]+G[i].w*k);
	}
	cout<<ans<<endl;
	return 0;
}

