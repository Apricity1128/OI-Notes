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

#define int long long
const int INF = 0x3f3f3f3f;
typedef pair<int,int> PII;
typedef pair<int,PII> PIII;
const int N = 2e5 + 10;
const int M = 1e6 + 10;
const int MOD = 1e9 + 7;

int n, m, k, t, T, ans, a[210][210];
map<PII, bool> ma, mm;
const int dx[] = {1, 0, -1, 0};
const int dy[] = {0, 1, 0, -1};
int x[N], y[N];

int subtask_k2(){
	int ans = 0;
	ans = (ans + n*(m-1) + m*(n-1)) % MOD;
	for(int i=1;i<=t;++i){
		for(int j=0;j<4;++j){
			int xx = x[i] + dx[j], yy = y[i] + dy[j];
			if(xx > 0 && yy > 0 && xx <= n && yy <= m && !mm[mk(xx,yy)])	ans = (ans-1+MOD)%MOD;
		}
		mm[mk(x[i], y[i])] = true;
	}
	return ans;
}
int ksm(int x,int m){
	int ans = 1;
	for(; m; m>>=1, x=x*x%MOD)	if(m&1)	ans = ans*x%MOD;
	return ans;
}

bool nbeside(int x,int y,int xx,int yy){
	if(x == xx && y == yy)	return false;
	for(int i=0;i<4;++i){
		if(x+dx[i] == xx && y+dy[i] == yy)	return false;
	}
	return true;
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	cin>>T; int inv2 = ksm(2, MOD-2), inv6 = ksm(6, MOD-2);
	while(T--){
		cin>>n>>m>>k>>t;
		for(int i=1;i<=t;++i)	cin>>x[i]>>y[i], ma[mk(x[i], y[i])] = true, a[x[i]][y[i]] = true;
		if(n<=20 && m<=20 && k==3){
			int ans = 0;
			for(int x1=1;x1<=n;++x1)
				for(int x2=1;x2<=n;++x2)
					for(int x3=1;x3<=n;++x3)
						for(int y1=1;y1<=m;++y1)
							for(int y2=1;y2<=m;++y2)
								for(int y3=1;y3<=m;++y3){
//									++ans, cout<<x1<<" "<<x2<<" "<<x3<<" "<<y1<<" "<<y2<<" "<<y3<<endl;
									if(nbeside(x1,y1,x2,y2) && nbeside(x1,y1,x3,y3) && nbeside(x2,y2,x3,y3)
									 &&!a[x1][y1] && !a[x2][y2] && !a[x3][y3])
										++ans;// cout<<x1<<" "<<x2<<" "<<x3<<" "<<y1<<" "<<y2<<" "<<y3<<endl;
								}
			cout<<ans%MOD*inv6%MOD<<endl;
			memset(a, 0, sizeof(a)), ma.clear();
			continue;
		}
		cout<<((n*m-t)%MOD*((n*m-t-1)%MOD)%MOD*inv2%MOD-subtask_k2()+MOD)%MOD<<endl;
		ma.clear(), mm.clear();
		memset(a, 0, sizeof(a));
	}
	return 0;
}
