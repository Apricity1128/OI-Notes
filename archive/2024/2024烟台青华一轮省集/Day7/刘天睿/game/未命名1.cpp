#include<bits/stdc++.h>
//#define int long long
#define For(i, a, b) for(int i = (a); i <= (b); i++)
#define Rof(i, a, b) for(int i = (a); i >= (b); i--)
using namespace std;
const int N = 1e5 + 5;
const int M = 1e6 + 5; 
int n, m;
struct edge{int u, v, w;}e[M];
vector<pair<int, int>> E[N];
bool check(int x, int y){
	if(x == 1 && y == 2) return true;
	if(x == 2 && y == 1) return true;
	if(x == 3 && y != 3) return true;
	if(x != 4 && y == 4) return true;
	return false; 
}
int get_id(bool c){
	if(!c) return 1;
	return 2;
}
int in[N], out[N], Ans[N];
vector<int> adj1[N], adj2[N];
bool fuck1[N], fuck2[N], vis[N];
void cfuck1(int now){
	fuck1[now] = true;
	for(int to : adj1[now])
		if(!fuck1[to]) cfuck1(to);
}
void cfuck2(int now){
	fuck2[now] = true;
	for(int to : adj2[now])
		if(!fuck2[to]) cfuck2(to);
}
bool dfs(int now, bool c){
	vis[now] = 1; Ans[now] = get_id(c);
	bool flag = 1;
	for(auto tmp : E[now]){
		int to = tmp.first, w = tmp.second;
		if(Ans[to] == 3 || Ans[to] == 4) continue;
		if(w){
			if(!vis[to]) flag &= dfs(to, !c);
			else if(Ans[to] == Ans[now]) flag = false;
		}
		else{
			if(!vis[to]) flag &= dfs(to, c);
			else if(Ans[to] != Ans[now]) flag = false;
		}
	}
	return flag;
}
void Solve(){
	freopen("game2.in","r",stdin);
	cin >> n >> m;
	For(i, 1, m){
		cin >> e[i].u >> e[i].v >> e[i].w;
		if(e[i].w) in[e[i].v]++, out[e[i].u]++;
		else{
			adj1[e[i].u].push_back(e[i].v);
			adj2[e[i].v].push_back(e[i].u);
		}
	}
	
	//检查哪些点可以是佬菜 
	For(i, 1, n){
		if(!fuck1[i] && out[i]) cfuck1(i);
		if(!fuck2[i] && in[i]) cfuck2(i);
	}
	For(i, 1, n){
		if(!fuck2[i] && in[i] == 0) Ans[i] = 3, vis[i] = 1;
		if(!fuck1[i] && out[i] == 0) Ans[i] = 4, vis[i] = 1;
	}
	for(int i=1;i<=n;i++) {
		cout<<Ans[i];
	}
	cout<<endl;
	//直接染色判断水火 
	For(i, 1, m){
		E[e[i].u].emplace_back(e[i].v, e[i].w);
		E[e[i].v].emplace_back(e[i].u, e[i].w);
	}
	bool flag = true;
	For(i, 1, n) if(!vis[i]) flag &= dfs(i, 0);
	if(!flag) return cout << "NO\n", void();
	
	For(i, 1, m){
		if(e[i].w) assert(check(Ans[e[i].u], Ans[e[i].v]));
		else assert(!check(Ans[e[i].u], Ans[e[i].v]));
	}
	
	cout << "YES\n";
	cout<<Ans[249]<<endl;return ;
	For(i, 1, n){
		if(Ans[i] == 1) cout << 'A';
		if(Ans[i] == 2) cout << 'B';
		if(Ans[i] == 3) cout << 'C';
		if(Ans[i] == 4) cout << 'D';
	}
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T = 1; //cin >> T;
    while(T--) Solve();
    return 0;
}
