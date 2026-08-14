#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e5+500;
vector<int>s[N];
bool vis[N],ins[N],op[N];
int dfn[N],low[N],cnt,tot,id[N];
stack<int>st;
vector<int>scc[N];
void tarjan(int x){
	dfn[x]=++cnt;
	low[x]=dfn[x];
	st.push(x);
	ins[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(!dfn[y]) {
			tarjan(y);
			low[x]=min(low[x],low[y]);
		}else{
			if(ins[y]) low[x]=min(low[x],dfn[y]);
		}
	}
	if(low[x]==dfn[x]) {
		++tot;
		while(!st.empty()) {
			int u=st.top();st.pop();
			scc[tot].push_back(u);
			ins[u]=0;
			id[u]=tot;
			if(u==x) {
				break;					
			}
		}
	}
}
int main(){
	int n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
//		s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		if(!dfn[i]) tarjan(i);
	}
	cout<<tot<<endl;
	for(int i=1;i<=n;i++) {
		if(!op[i]) {
			sort(scc[id[i]].begin(),scc[id[i]].end());
			for(int j=0;j<scc[id[i]].size();j++) {
				printf("%d ",scc[id[i]][j]);op[scc[id[i]][j]]=1;
			}
			printf("\n");
		}
	}
	return 0;
}

