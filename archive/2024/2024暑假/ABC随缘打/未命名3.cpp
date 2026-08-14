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
const int N=205;
bool vis[N][N];
int a[N],tag[N];
vector<int>leaf,s[N];
void dfs(int x,int fa) {
	int cnt=0;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		cnt++;
	}
	if(cnt==0) leaf.push_back(x),tag[x]=1;
}
int n;
void work(int x,int fa) {
	if(tag[x]) return ;
	for(int y:s[x]) {
		if(y==fa) continue;
		work(y,x);
		vis[x][a[y]]=1;
	}
	for(int i=0;i<=n;i++) {
		if(!vis[x][i]) {
			a[x]=i;break;
		}
	}
}
int ans[N];
void solve(int len) {
	if(len==leaf.size()) {
		memset(vis,0,sizeof vis);
		work(1,0);ans[a[1]]++;return ;
	}
	for(int i=0;i<=n;i++) {
		a[leaf[len]]=i;solve(len+1);
	}
} 
signed main() {
    freopen("mex.in","r",stdin);
    freopen("mex.out","w",stdout);
    n=read();
    for(int i=1;i<n;i++) {
    	int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	dfs(1,0);solve(0);
	for(int i=0;i<=n;i++) cout<<ans[i]<<"\n";
    return 0;
}
