#include <bits/stdc++.h>
using namespace std;
const int N=5e5+10,M=4e6+100;
vector<int>ans[N];
int n,m;
int s[M],top,dcc,low[N],dfn[N],idx,tot,cut[M];
int cnt=1,fir[N],nxt[M],to[M];
inline void add(int u, int v) {
	to[++cnt] = v;
	nxt[cnt] = fir[u];
	fir[u] = cnt;
}
void tarjan(int u,int fa){
	int son=0;
	low[u]=dfn[u]=++tot;
	for(int i=fir[u];i;i=nxt[i]){
		int v=to[i];
		if(!dfn[v]){
			tarjan(v,i);
			low[u]=min(low[u],low[v]);
			if(low[v]==dfn[v]){
				cut[i]=cut[i^1]=1;
			}
		}else if(i!=(fa^1)) low[u]=min(low[u],dfn[v]);
	}
}
void dfs(int x){
	s[x]=dcc;
	if(x) ans[dcc].push_back(x);
	for(int i=fir[x];i;i=nxt[i]){
		int y=to[i];
		if(s[y]||cut[i]) continue;
		dfs(y);
	}
}
int main(){
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	for(int i=1;i<=n;i++) {
		if(!dfn[i]){
			tarjan(i,0);
		}
	}
	for(int i=1;i<=n;i++){
		if(!s[i]){
			++dcc;
			dfs(i);
		}
	}
	cout<<dcc<<endl;
	for(int i=1;i<=dcc;i++){
		cout<<ans[i].size()<<" ";
		for(int j=1;j<=ans[i].size();j++) cout<<ans[i][j-1]<<" ";
		cout<<endl;
	}
	
	return 0;
}

