#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ov.in","r",stdin);
	freopen("ov.out","w",stdout);
}
int dp[105][525],a[105],vis[525];
const int mod=1e9+7;
struct node{
	int v,w;
};
vector<node>s[525];
int mp[525],cnt=0;
void dfs(int x,int res) {
	cout<<x<<" "<<res<<endl; 
	if(vis[x]) return ;
	vis[x]=1;
	if(res==0) {
	cout<<"T\n";cnt++;
		return ;}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(w==0) continue;
		cout<<x<<"->"<<y<<endl;dfs(y,(res&y));
		 
	}
}
int b[1010];
void work() {
	int n=read(),t=511,res=0;
	for(int i=1;i<=n;i++) a[i]=read(),t=max(t,a[i]),mp[a[i]]=1,b[i]=a[i];
	int tot=n;
	mp[0]=0;
//	for(int i=1;i<=tot;i++) {
//		for(int j=1;j<=tot;j++) {
//			if(j!=i) 
//				s[a[i]].push_back(node{(a[j]),a[j]});
//		}
//	}
//	int ans=0;
//	for(int i=1;i<=tot;i++) {
////		cout<<a[i]<<" ";
//		memset(vis,0,sizeof vis);
//		cnt=0;
//		dfs(a[i],a[i]);
//		cout<<cnt<<endl;
//		ans+=cnt;
//		return ;
//	}
//	cout<<ans/2<<endl;
	dp[1][t]=1;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=t;j++) {
			if(dp[i][j]>=1) {
			}
//			cout<<dp[i][j]<<" "; 
			dp[i+1][j]+=dp[i][j];
			if((j&a[i])==0&&(dp[i][j])) {
				res=(res+dp[i][j])%mod;
			}
			else if((j|a[i])!=a[i]) dp[i+1][(j&a[i])]+=dp[i][j];
		}
	}
//	for(int i=1;i<=t;i++) cout<<dp[n-1][i]<<endl;
	cout<<res<<endl;
}
signed main() {
	fil();
	int T=read();while(T--) work();
	return 0;
}
/*
1
6
5 7 8 9 13 20
*/
