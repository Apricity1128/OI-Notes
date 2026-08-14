#include <bits/stdc++.h>
using namespace std;
#define int long long
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
void fil(){
	freopen("mineral.in","r",stdin);
	freopen("mineral.out","w",stdout);
}
const int N=1e6+100;
int a[N],dfn[N],low[N],id[N],cnt,n,m;
vector<int>s[N],s2[N];
stack<int>st;
int tot;
int b[N];
void tarjan(int x,int fa) {
	st.push(x);
	dfn[x]=low[x]=++cnt;
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(!dfn[y]) {
			tarjan(y,x);
			low[x]=min(low[x],low[y]);
		}else if(!id[y]){
			low[x]=min(low[x],dfn[y]);
		}
	}
	if(dfn[x]==low[x]) {
		tot++;
		while(1) {
			int u=st.top();st.pop();
			id[u]=tot;
			b[id[u]]+=a[u];
			if(u==x) break;
		}
	}
}
int dp[N],p[N];
signed main(){
	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		if(u==v) continue;
		s[u].push_back(v);
	}
	for(int i=1;i<=n;i++) {
		if(!dfn[i]) tarjan(i,0);
	}
	for(int i=1;i<=n;i++) {
		for(int j=0;j<s[i].size();j++) {
			if(id[i]!=id[s[i][j]]) {
				s2[id[s[i][j]]].push_back(id[i]);
			}
		}
	}
	int ans=0;
	for(int i=tot;i>=1;i--) {
		int u=i;
		for(int j=0;j<s2[u].size();j++) {
			int v=s2[u][j];
			dp[u]=max(dp[v],dp[u]);
		}
		dp[u]+=b[u];
		ans=max(ans,dp[u]);
	}
	cout<<ans;
	return 0;
}

