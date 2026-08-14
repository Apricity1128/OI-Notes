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
const int N=5e5+5000;
int deg[N];
pii e[N];
map<int,int>mp[N];
vector<int>s[N],g[N];
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
void work() {
	int n=read(),m=read();
	for(int i=1;i<=n;i++) s[i].clear(),g[i].clear(),mp[i].clear();;
	for(int i=1;i<=n;i++) deg[i]=0;
	for(int i=1;i<=m;i++) {
		int op=read();int u=read(),v=read();
		if(op==1) {
			s[u].push_back(v);deg[v]++;
		}else {
			g[u].push_back(v);g[v].push_back(u);
		}
		e[i]=pii(u,v);
	}
	queue<int>q;
	for(int i=1;i<=n;i++) if(deg[i]==0) q.push(i);
	while(!q.empty()) {
		int x=q.front();q.pop();
		for(int y:s[x]) {
			deg[y]--;if(deg[y]==0) q.push(y);
		}
		for(int y:g[x]) {
			if(mp[x][y]!=0) continue;
			mp[x][y]=1;mp[y][x]=-1;
		}
	}
	for(int i=1;i<=n;i++) {
		if(deg[i]>0) {
			puts("NO");return ;
		}
	}
	puts("YES");
	for(int i=1;i<=m;i++) {
		int u=e[i].fi,v=e[i].se;
		if(mp[u][v]==-1) {
			swap(u,v);
		}
		cout<<u<<" "<<v<<"\n";
	}
}
signed main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}
