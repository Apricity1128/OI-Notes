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
const int N = 5e6 + 10;
const int M = 1e6 + 10;
const int MOD = 1e9 + 7;

int n, m, a[N], b[N], c[N];
int q[N], head, tail, tot;
long long sumb, sumc, ans, tmp, pr, sf, val;

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	cin>>n>>m>>val;
	for(int i=1;i<=n;++i)   cin>>a[i];
	head = 1, tail = 0;
	for(int i=1;i<=n;++i){
		if(i < m)	pr = max((int)pr, a[i]);
		if(i > n-m+1)	sf = max((int)sf, a[i]);
		while(head <= tail && a[q[tail]] <= a[i])	--tail;
		q[++tail] = i;
		while(head <= tail && i-q[head] >= m)	++head;
		b[i] = a[q[head]];
		if(i>=m)	tmp += b[i];
	}
//	cout<<tmp<<endl;
	--m; head = 1, tail = 0;
	for(int i=1;i<=n;++i){
		while(head <= tail && a[q[tail]] <= a[i])	--tail;
		q[++tail] = i;
		while(head <= tail && i-q[head] >= m)	++head;
		c[i] = a[q[head]];
//		cout<<c[i]<<" ";
	}
//	cout<<endl;
	for(int i=0;i<=n;++i){
		if(i<=n-m && i != 0)	sumb += b[i+m];
		if(i<=n-m)	sumc += max(c[i+m], (int)val);
		if(i>m)	sumb -= b[i];
		if(i>=m+1)	sumc -= max(c[i-1], (int)val);
//		cout<<i<<" "<<sumb<<" "<<sumc<<endl;
		ans = max(ans, sumc - sumb);
	}
	cout<<tmp+ans<<endl;
	return 0;
}
