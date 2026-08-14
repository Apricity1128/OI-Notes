#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
#define db if(0)
const int N=2e5+500;
int cnt;
vector<int>s[N],sc[N];
bool ins[N];
ll val[N],v[N],siz[N],scc[N];
vector<int>Scc[N];
int dp1[N],dfn[N],low[N];
ll dp2[N];
stack<int>st;
int tot;
void tarjan(int x) {
	dfn[x]=low[x]=++cnt;
	st.push(x);
	ins[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(!dfn[y]) {
			tarjan(y);
			low[x]=min(low[x],low[y]);
		}else if(ins[y]) {
			low[x]=min(low[x],dfn[y]);
		}
	}
	if(dfn[x]==low[x]) {
		tot++;
		while(1) {
			int t=st.top();st.pop();
			Scc[tot].push_back(t);
			val[tot]+=v[t];
			scc[t]=tot;	
			ins[t]=0;
			siz[tot]++; 
			if(t==x) break;
		} 
	}
}
int ans1;
ll ans2;
int du[N];
void popsort() {
	queue<int>q;
	for(int i=1;i<=tot;i++) {
		for(int j=0;j<sc[i].size();j++) {
			du[sc[i][j]]++;
		}
	}
	for(int i=1;i<=tot;i++) {
		if(du[i]==0) {
			q.push(i);	
			dp1[i]=siz[i];
			dp2[i]=val[i];
			ans1=max(ans1,dp1[i]);
		}
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
		for(auto y:sc[x]) {
			if(dp1[x]+siz[y]>dp1[y]) {
				dp1[y]=dp1[x]+siz[y];
				dp2[y]=dp2[x]+val[y];
			}else if(dp1[x]+siz[y]==dp1[y]) {
				dp2[y]=min(dp2[y],dp2[x]+val[y]);
			}
			ans1=max(ans1,dp1[y]);
			du[y]--;
			if(du[y]==0) q.push(y);
		}
	}
}
void work() {
	ans2=1e17;
	int n=read(),m=read();
	for(int i=1;i<=tot;i++) {
		sc[i].clear();
		Scc[i].clear();
		val[i]=dp1[i]=dp2[i]=du[i]=siz[i]=0;
	}
	tot=0;
	for(int i=1;i<=n;i++) {
		dfn[i]=low[i]=scc[i]=0;
		s[i].clear();
		v[i]=read();	
	}
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		if(u==v) continue;
		s[u].push_back(v);
	}
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end());
		s[i].erase(unique(s[i].begin(),s[i].end()),s[i].end());
	}
	
	for(int i=1;i<=n;i++) {
		if(!dfn[i]) tarjan(i);
	}
	for(int i=1;i<=n;i++) {
		for(auto y:s[i]){
			if(scc[i]!=scc[y]) sc[scc[i]].push_back(scc[y]);
		}
	}
	for(int i=1;i<=tot;i++) {
		sort(sc[i].begin(),sc[i].end());
		sc[i].erase(unique(sc[i].begin(),sc[i].end()),sc[i].end());
	}
//	cout<<"tot:\n"<<tot<<endl;
	popsort();
	for(int i=1;i<=tot;i++) {
		if(dp1[i]==ans1) ans2=min(ans2,dp2[i]); 
	}
	cout<<ans1<<" "<<ans2<<endl;
	ans1=0;
	ans2=1e17;
}
int main(){
	//fil();
	int t=read();
	while(t--) work();
	return 0;
}
