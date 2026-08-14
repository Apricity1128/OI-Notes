#include <bits/stdc++.h>
#define ll long long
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
const int N=2e5+5;
vector<int>s[N]; 
stack<int>st;
int dfn[N],low[N],ins[N],scc[N]; 
int cnt,tot;
void tarjan(int x) {
	st.push(x);
	dfn[x]=low[x]=++cnt;
	ins[x]=1;
	for(int y:s[x]) {
		if(!dfn[y]) {
			tarjan(y);
			low[x]=min(low[x],low[y]);
		}else if(ins[y]) {
			low[x]=min(low[x],dfn[y]);
		}
	}
	if(dfn[x]==low[x]) {
		tot++;
		while(!st.empty()) {
			int t=st.top();st.pop();ins[t]=0;
			scc[t]=tot;
			if(t==x) {
				break;	
			}
		}
	}
} 
int w[N],e[N];
void work() {
	int n=read();
	cnt=tot=0;while(!st.empty())st.pop();
	int m=100000;
	for(int i=1;i<=m;i++) {
		for(int j=2;i*j<=m;j++) s[i].push_back(i*j);
	}
	for(int i=1;i<=n;i++) w[i]=read();
	for(int i=1;i<=n;i++) {
		e[i]=read();s[w[i]].push_back(e[i]);
	}
	tarjan(1);
	for(int i=1;i<=m;i++) {
//		if(!dfn[i]) tarjan(i);
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		if(scc[w[i]]==scc[e[i]]) {
			ans++;
		}
	}
	printf("%d\n",ans);
	for(int i=1;i<=m;i++) s[i].clear(),dfn[i]=ins[i]=scc[i]=low[i]=w[i]=e[i]=0;
	return ;
}
int main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}

