#include <bits/stdc++.h>
#define ll long long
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
int n,m,mod;
stack<int> st;
const int N=1e5+100;
vector<int> s[N],ss[N],scc[N];
bool ins[N];
int dfn[N],low[N],tot,id[N],cnt;
void tarjan(int x){
	st.push(x);
	ins[x]=1;
	dfn[x]=++cnt,low[x]=dfn[x];
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(!dfn[y]) {
			tarjan(y);
			low[x]=min(low[x],low[y]);
		}else{
			if(ins[y]) low[x]=min(low[x],dfn[y]);
		}
	} 
	if(low[x]==dfn[x]) {
		tot++;
		while(!st.empty()) {
			int t=st.top();st.pop();
			ins[t]=0;
			id[t]=tot;
			scc[tot].push_back(t);
			if(t==x) break;
		}
	}
} 
int dp[N],len[N];
const int DEBUG=0;
#define debug if(DEBUG==1) 
int main(){
	//fil();
	n=read(),m=read(),mod=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
	}	
	for(int i=1;i<=n;i++) {
		if(!dfn[i]) tarjan(i);
	}
//	cout<<tot<<endl;
	for(int i=1;i<=tot;i++){
		for(int j=0;j<scc[i].size();j++){
			int x=scc[i][j];
			for(int k=0;k<s[x].size();k++) {
				int y=id[s[x][k]];
				if(i!=y) ss[i].push_back(y);
			}
		}
		sort(ss[i].begin(),ss[i].end());
		ss[i].erase(unique(ss[i].begin(),ss[i].end()),ss[i].end());
	}
	int ans1=0,ans2=0;
	for(int i=1;i<=tot;i++) {
		if(ss[i].size()==0) len[i]=1;
		for(int j=0;j<ss[i].size();j++) {
			int y=ss[i][j];

			debug	cout<<"y:"<<y<<"\n";

			if(dp[y]>dp[i]) {
				dp[i]=dp[y];
				len[i]=len[y];
			debug	cout<<"1";
			}
			else if(dp[y]==dp[i]) {
				len[i]+=len[y];
				len[i]%=mod;
			debug	cout<<"2";
			}			
			debug cout<<endl;
		}
		dp[i]+=(scc[i].size());
//		len[i]++;
		if(dp[i]>ans1) {
			ans1=dp[i];
			ans2=len[i];
		}else if(dp[i]==ans1) {
			ans2+=len[i];
			ans2%=mod;
		}
	debug	cout<<i<<" "<<dp[i]<<" "<<len[i]<<endl;
	}	
	cout<<ans1<<"\n"<<ans2%mod;
	
	
	return 0;
}

