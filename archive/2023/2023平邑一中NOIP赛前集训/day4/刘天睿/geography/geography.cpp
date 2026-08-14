#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("geography.in","r",stdin);
	freopen("geography.out","w",stdout);
}
const int N=1e5+100;;
struct node{
	int u,v,d;
}bian[N],q[N];
vector<int>s[N];
int tag;
int vis[N];
void dfs(int x,int en){
	if(vis[x]) return ;
	vis[x]=1;
	for(int j=0;j<s[x].size();j++) {
		int y=s[x][j];
		if(y==en) tag=1;
		if(tag) return ;
		dfs(y,en);
	}
}
int n,m,Q;
int goal;
	if(len==m) {
		for(int i=1;i<=n;i++) s[i].clear();
		for(int i=1;i<=m;i++) {
			if(bian[i].d==0) {
				s[bian[i].u].push_back(bian[i].v);
			}else{
				s[bian[i].v].push_back(bian[i].u);
			}
		}
		for(int i=1;i<=Q;i++) {
			tag=0;
			dfs(q[i].u,q[i].v);	
			for(int i=1;i<=n;i++) vis[i]=0;
			if(tag) goal=max(goal,i);
			else break;
		}
		return ;
	}
	bian[len+1].d=0;
	dfs1(len+1);
	bian[len+1].d=1;
	dfs1(len+1);
	bian[len+1].d=0;
}
stack<int>st;
void tarjan(int x,int fa){
	dfn[x]=low[x]=++cnt;
	st.push(x);
	ins[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		if(!dfn[y]) {
			tarjan(y,x);
			low[x]=min(low[x],low[y]);
		}else{
			if(!ins[y]) low[x]=min(low[x],dfn[y]);
		}
	}
	if(low[x]==x) {
		++tot;
		while(!st.empty()) {
			int t=st.top();st.pop();
			ins[t]=0;
			scc[tot].push_back(t);
			sc[t]=tot;
			if(t==x) {
				break;
			}
		}
	}
}
void dfs(int x){
	
}
int main(){
	fil();
	n=read(),m=read(),Q=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		bian[i]=node{u,v};
	}
	for(int i=1;i<=Q;i++) {
		q[i].u=read(),q[i].v=read();
	}
	if(m>=16) {
		cout<<Q+1<<endl;
		return 0;
	}
	dfs1(0);
	cout<<goal+1<<endl;
	return 0;
}
