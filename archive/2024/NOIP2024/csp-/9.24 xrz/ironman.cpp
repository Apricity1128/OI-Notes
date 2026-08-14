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
int tot;const int N=5e5+50;
int dfn[N],low[N],st[N],w[N],tp,num,cnt;
vector<int>g[N],s[N];
void tarjan(int x,int fa) {
	dfn[x]=low[x]=++tot;
	st[++tp]=x;num++;
	for(int y:s[x]) {
		if(y==fa) continue;
		if(!dfn[y]) {
			tarjan(y,x);
			low[x]=min(low[x],low[y]);
			if(low[y]<dfn[x]) continue;
			++cnt;
			int u=0;
			while(u!=y) {
				u=st[tp];
				w[st[tp]]=-1;
				g[st[tp]].push_back(cnt);g[cnt].push_back(st[tp]);tp--;
			}
			w[x]=-1;
			g[x].push_back(cnt);g[cnt].push_back(x);
			w[cnt]=g[cnt].size();
		}else{
			low[x]=min(low[x],dfn[y]);
		}
	}
}
int siz[N],n,m,ans;
void dfs(int x,int fa) {
	siz[x]=(x<=n);
	for(int y:g[x]) {
		if(y==fa) continue;
		dfs(y,x);
		ans+=w[x]*siz[x]*siz[y];
		siz[x]+=siz[y];
	}
	ans+=w[x]*(num-siz[x])*siz[x];
}

signed main(){
//	fil();
	n=read(),m=read();
	cnt=n;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		if(!dfn[i]) {
			num=0;
			tarjan(i,0);--tp;
			dfs(i,0);
		}
	}
	cout<<ans*2<<endl;
	return 0;
}

