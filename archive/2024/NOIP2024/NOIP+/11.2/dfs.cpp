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
const int N=5e5+500;
int f[N],ans;vector<int>s[N];int deg[N];
void dfs(int x,int fa) {
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		if(deg[y]==2&&deg[x]==3) {
			ans+=f[x];
			f[x]++;
		}
		if(deg[y]==3&&deg[x]==3) {
			ans+=f[x]*f[y];
			f[x]+=f[y];
		}
		if(deg[x]==2) {
			ans+=f[y];
		}
	}
}
signed main(){
	//fil();
	int n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
		deg[u]++,deg[v]++;
	}
	dfs(1,0);cout<<ans<<"\n";
	return 0;
}


