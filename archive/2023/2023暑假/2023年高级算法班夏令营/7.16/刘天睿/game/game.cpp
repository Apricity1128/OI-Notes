#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e6+100;
ll n,w[N];
struct node{
	int v;
	ll w;
};
ll read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
vector<node>s[N];
ll f[N],ans=0,fp[N],dp[N],dpp[N],leaf[N];
void dfs1(int x,int fa){
	if(x!=1&&s[x].size()==1) {
		leaf[x]=1;
	}
	
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		ll z=s[x][i].w;
		if(y==fa) continue;
		dfs1(y,x);
		if(f[y]+z>=f[x]) {	
			fp[x]=f[x];	
			f[x]=f[y]+z; /*
			1. line23,24交换位置 
			2. 没写else 
			*/ 
		}else{
			fp[x]=max(fp[x],f[y]+z);
		}
	}
}
void dfs2(int u,int fa){
	for(int i=0;i<s[u].size();i++) {
		int v=s[u][i].v;
		if(v==fa) continue;	
		ll z=s[u][i].w;
		if(f[v]+z!=dp[u]) {
			dp[v]=dp[u]+z;
			dpp[v]=f[v];
		}else{
			if(leaf[v]) {
				dp[v]=dp[u];
				continue;
			}
			if(dpp[u]+z>=f[v]) {
				dp[v]=dpp[u]+z;
				dpp[v]=f[v];
			}else{
				dp[v]=f[v];
				dpp[v]=max(dpp[u]+z,fp[v]);
			}
		}
		dfs2(v,u);
	}
}
int main(){
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
	cin>>n;
	for(int i=1;i<=n;i++) scanf("%lld",&w[i]);
	int x,y;
	ll z;
	for(int i=1;i<n;i++) {
		scanf("%d%d%lld",&x,&y,&z);
		s[x].push_back(node{y,z});
		s[y].push_back(node{x,z});
	}
	dfs1(1,0);
	dp[1]=f[1],dpp[1]=fp[1];
	ans=dp[1]*w[1];
	dfs2(1,0);
	for(int i=1;i<=n;i++) {
		ans=max(ans,dp[i]*w[i]);
	}
	cout<<ans<<endl; 
	return 0;
}

