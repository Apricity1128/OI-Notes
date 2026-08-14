# include <bits/stdc++.h>
using namespace std;
namespace Base{
	# define mr make_pair
	typedef long long ll;
	typedef double db;
	const int inf = 0x3f3f3f3f, INF = 0x7fffffff;
	const ll  infll = 0x3f3f3f3f3f3f3f3fll, INFll = 0x7fffffffffffffffll;
	template<typename T> void read(T &x){
    	x = 0; int fh = 1; double num = 1.0; char ch = getchar();
		while (!isdigit(ch)){ if (ch == '-') fh = -1; ch = getchar(); }
		while (isdigit(ch)){ x = x * 10 + ch - '0'; ch = getchar(); }
	    if (ch == '.'){
	    	ch = getchar();
	    	while (isdigit(ch)){num /= 10; x = x + num * (ch - '0'); ch = getchar();}
		}
		x = x * fh;
	}
	template<typename T> void chmax(T &x, T y){x = x < y ? y : x;}
	template<typename T> void chmin(T &x, T y){x = x > y ? y : x;}
}
using namespace Base;

const int N = 1000010;
int n, dp[N], nxt[3][N];
ll num[3][N];
map <ll, int> mp;
struct Node{
	int id, pos, score;
};
vector <Node> q[N];
void insert(int x, int y, int score){
	int id, pos;
	chmax(dp[max(x, y)], score);
	if (x <= y) id = 1, pos = y;
		else id = 0, pos = x;
	q[min(x, y)].push_back((Node){id, pos, score});
}
void upd(int x, int y, int score){
	int nxt_pos = nxt[0][x + 1];
	if (nxt_pos <= n) insert(nxt_pos, y, score + 1);
	nxt_pos = nxt[1][y + 1];
	if (nxt_pos <= n) insert(x, nxt_pos, score + 1);
	nxt_pos = nxt[2][max(x, y) + 1];
	if (nxt_pos <= n) insert(nxt_pos, nxt_pos, score + 1);
}
int main(){
	freopen("zero.in", "r", stdin);
	freopen("zero.out", "w", stdout);
	read(n);
	for (int i = 0; i <= 1; i++)
		for (int j = 1; j <= n; j++)
			read(num[i][j]);
	for (int j = 1; j <= n; j++) num[2][j] = num[0][j] + num[1][j];
	for (int i = 0; i <= 2; i++){
		ll sum = 0;
		mp.clear();
		mp[0] = n;
		for (int j = n; j >= 1; j--){
			sum += num[i][j];
			if (mp.find(sum) != mp.end()) 
				nxt[i][j] = mp[sum];
				else nxt[i][j] = inf;
			mp[sum] = j - 1;
		}
		nxt[i][n + 1] = inf;
		for (int j = n; j >= 1; j--) nxt[i][j] = min(nxt[i][j], nxt[i][j + 1]);
	}
	dp[0] = 0;
	for (int i = 0; i < n; i++){
		upd(i, i, dp[i]);
		int mn[2] = {inf, inf};
			for (unsigned j = 0; j < q[i].size(); j++)
				if (q[i][j].score == dp[i] + 1) chmin(mn[q[i][j].id], q[i][j].pos);
		if (mn[0] != inf) upd(mn[0], i, dp[i] + 1);	
		if (mn[1] != inf) upd(i, mn[1], dp[i] + 1);
	}
	int ans = 0;
	for (int i = 1; i <= n; i++) chmax(ans, dp[i]);
	printf("%d\n", ans);
    return 0;
}

