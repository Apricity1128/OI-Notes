#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
using namespace std;
typedef long long ll;

char buf[1<<20], *p1, *p2;
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)

inline ll read() {
	ll x=0, f=1; char ch=getchar();
	while (ch<'0'||ch>'9') {if (ch=='-') f=-1; ch=getchar();}
	while (ch>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48), ch=getchar();
	return x*f;
}

#define N 200010
#define M 1000010
int T;
int n, m;
bool vis[N];
int sfa[N];
int find(int x) {return x==sfa[x]?x:sfa[x]=find(sfa[x]);}

#define v e[i].to
int head[N], ed[N], tot;
struct edge {int to, nxt, val; bool tag;} e[M<<1];
void add_edge(int x, int y, int z, bool tag) {
	e[++tot]={y, 0, z, tag};
	if (ed[x]) e[ed[x]].nxt=tot, ed[x]=tot;
	if (!head[x]) head[x]=ed[x]=tot;
}

namespace case1 {
	bool ans;
	void dfs(int u) {
		vis[u]=1;
		for (int i=head[u]; i; i=e[i].nxt) {
			if (vis[v]) continue;
			ans&=e[i].tag;
			dfs(v);
		}
	}
	void main() {
		for (int i=1; i<=n; ++i) {
			memset(vis, 0, sizeof(vis)), ans=1;
			dfs(i);
			printf("%d", ans);
		}
	}
}

namespace case2 {
	int rt, pre[N];
	bool circ[N], ans[N], vis1[N];
	int dfs1(int u, int fa) {
		vis1[u]=1;
		for (int i=head[u]; i; i=e[i].nxt) {
			if (v==fa) continue;
			if (vis1[v]) return u;
			pre[v]=u;
			int res=dfs1(v, u);
			if (res) return res;
		}
		return 0;
	}
	void dfs2(int u, int fa) {
		vis[u]=1; if (circ[u]) fa=u; ans[u]=ans[fa];
		for (int i=head[u]; i; i=e[i].nxt) {
			if (vis[v]) continue;
			dfs2(v, fa);
		}
	}
	void main() {
		memset(ans, 0, sizeof(ans));
		memset(vis1, 0, sizeof(vis1));
		memset(circ, 0, sizeof(circ));
		memset(pre, 0, sizeof(pre));
		memset(vis, 0, sizeof(vis));
		rt=dfs1(1, 1);
		for (int i=rt; i; i=pre[i]) circ[i]=1;
		memset(ans, 0, sizeof(ans));
		for (int u=rt; u; u=pre[u]) {
			for (int i=head[u]; i; i=e[i].nxt) if (!e[i].tag) ans[u]=1;
		}
		memset(vis, 0, sizeof(vis));
		dfs2(rt, rt);
		for (int i=1; i<=n; ++i) printf("%d", ans[i]);
	}
}

namespace case3 {
	int st[N], dfn[N], tim;
	int tag[N]; bool ans[N];
	bool chk() {
		for (int u=1; u<=n; ++u) {
			int cnt=0;
			for (int i=head[u]; i; i=e[i].nxt) cnt+=e[i].tag;
			if (cnt>2) return 0;
		}
		return 1;
	}
	void dfs(int u) {
		vis[u]=1, dfn[++tim]=u, st[u]=tim;
		for (int i=head[u]; i; i=e[i].nxt) {
			if (!e[i].tag) continue;
			if (vis[v]) continue;
			dfs(v);
		}
	}
	void main() {
		memset(vis, 0, sizeof(vis));
		memset(tag, 0, sizeof(tag));
		tim=0;
		for (int i=1; i<=n; ++i) {
			if (!vis[i]) dfs(i);
		}
		for (int u=1; u<=n; ++u) {
			for (int i=head[u]; i; i=e[i].nxt) {
				if (st[v]-st[u]<=1) continue;
				++tag[st[u]+1], --tag[st[v]];
			}
		}
		for (int i=1; i<=n; ++i) {
			tag[i]+=tag[i-1];
			if (tag[i]==0) ans[dfn[i]]=1;
		}
		// puts(""); for (int i=1; i<=n; ++i) printf("%d ", tag[i]); puts("");
		for (int i=1; i<=n; ++i) {
			printf("%d", ans[i]);
		}
	}
}

signed main() {
	freopen("tree.in", "r", stdin);
	freopen("tree.out", "w", stdout);
	T=read(); while (T--) {
		n=read(), m=read();
		memset(head, 0, sizeof(head)), memset(ed, 0, sizeof(ed)), tot=0;
		for (int i=1; i<=n; ++i) sfa[i]=i;
		for (int i=1; i<=m; ++i) {
			int x=read(), y=read(), fx=find(x), fy=find(y);
			bool tag=0; if (fx!=fy) sfa[fx]=fy, tag=1;
			add_edge(x, y, i, tag), add_edge(y, x, i, tag);
		}
		// case1::main();
		// printf("%d | ", case3::chk());
		if (case3::chk()) case3::main();
		else if (n==m) case2::main();
		else if (n<=5000) case1::main();
		puts("");
	}
	return 0;
}
