#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
#include<stack>
#include<algorithm>
#include<map>
#include<iomanip>
#include<unordered_map>

#include<bitset>
#include<set>

#include<deque>
#include<cassert>
#include<cstdlib>
#include<cmath>
#include<ctime>
#include<vector>
#include<random>

#define fi first
#define se second
#define pb push_back
#define mk make_pair
#define DBG cerr << __LINE__ << ' ' << __FUNCTION__ << endl

#define DRE default_random_engine
#define UID uniform_int_distribution
#define y0 Y0
#define y1 Y1

#define pi acos(-1)
#define eps (1e-8)
#define endl '\n'

using namespace std;

const int INF = 0x3f3f3f3f;
typedef pair<int,int> PII;
typedef pair<int,PII> PIII;
const int N = 2e5 + 10;
const int M = 1e6 + 10;
const int MOD = 1e9 + 7;

int n, m, T;
vector<PII> g[N];
struct edge{
	int u, v, w;
	bool operator < (const edge &other) const { return w < other.w; }
}e[M];

int fa[N];
int find(int x){ return x == fa[x] ? fa[x] : fa[x] = find(fa[x]); }
int kruskal(){
	int ans = 0;
	for(int i=1;i<=n;++i)	fa[i] = i;
	for(int i=1;i<=m;++i){
		int fx = find(e[i].u), fy = find(e[i].v);
		if(fx == fy)	continue;
		ans += e[i].w, fa[fx] = fy;
	}
	return ans;
}

bool vis[N];
int dfs(int x){
	vis[x] = true;
	int ans = 0;
	for(auto y:g[x])
		if(!vis[y.fi])	ans += y.se + dfs(y.fi);
	return ans;
}
int fault_algorithm(int x){
	memset(vis, 0, sizeof(vis));
	return dfs(x);
}

namespace sa{
	vector<int> cir;
	bool oncir[N], vis[N];
	int st[N], top, bl[N];
	bool del[M];
	vector<edge> eoncir;
	void find_circle(int x){
//		cerr<<x<<endl;
//		for(int i=1;i<=top;++i)
//			cerr<<st[top]<<" ";
//		cout<<endl;
		if(vis[x]){
			while(st[top+1] != x)	oncir[st[top]] = true, cir.pb(st[top--]);
			return ;
		}
		st[++top] = x, vis[x] = true;
		for(auto y : g[x]){
			if(cir.size())	return ;
			if(!del[y.se])	del[y.se] = true, find_circle(y.fi);
		}
		--top;
	}
	void dfs(int x, int rt, int fa){
		bl[x] = rt;
		for(auto y:g[x])
			if(y.fi != fa && !oncir[y.fi])	dfs(y.fi, rt, x);
	}
	void solve(){
		find_circle(1);
		for(int i=0;i<cir.size();++i){
			int x = cir[i], y = cir[(i+1)%cir.size()];
			for(auto e : g[x])
				if(e.fi == y)	eoncir.pb(edge{x, y, e.se});
		}
		for(int x:cir)	dfs(x, x, 0);
		sort(eoncir.begin(), eoncir.end());
		int x = eoncir.back().u, y = eoncir.back().v;
		for(int i=1;i<=n;++i)
			cout<<(bl[i] == x || bl[i] == y);
		cout<<endl;
		cir.clear(), eoncir.clear();
		for(int i=1;i<=n;++i)	oncir[i] = vis[i] = false, g[i].clear();
		for(int i=1;i<=m;++i)	del[i] = false;
		top = 0;
	}
}

signed main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout); 
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=m;++i)	cin>>e[i].u>>e[i].v, e[i].w = i, g[e[i].u].pb(mk(e[i].v, e[i].w)), g[e[i].v].pb(mk(e[i].u, e[i].w));
		if(n == m){ sa::solve(); continue; }
		int real = kruskal();
		for(int i=1;i<=n;++i)	cout<<(fault_algorithm(i) == real);
		cout<<endl;
		for(int i=1;i<=n;++i)	g[i].clear();
	}
	return 0;
}
