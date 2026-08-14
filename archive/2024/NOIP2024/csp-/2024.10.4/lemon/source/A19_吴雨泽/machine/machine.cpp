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
const int N = 5e5 + 10;
const int M = 1e6 + 10;
const int MOD = 1e9 + 7;

int root[N], idx;
int s[N<<5], ls[N<<5], rs[N<<5];
void update(int &p,int q,int l,int r,int x,int k){
	if(!p)	p = ++idx;
	s[p] = s[q] + 1, ls[p] = ls[q], rs[p] = rs[q];
	if(l == r)	return ;
	int mid = l+r>>1;
	if(x <= mid)	update(ls[p], ls[q], l, mid, x, k);
	else	update(rs[p], rs[q], mid+1, r, x, k);
}
int query(int p,int l,int r,int left,int right){
	if(!p)	return 0;
	if(left <= l && r <= right)	return s[p];
	int mid = l+r>>1, res = 0;
	if(left <= mid)	res += query(ls[p], l, mid, left, right);
	if(right > mid)	res += query(rs[p], mid+1, r, left, right);
	return res;
}

struct opt{
	int opt, l, r, type, x, idx, dcd;
}op[N];
int n, q, nxt[N], bl[N], pre[N], r[N];
bool chgd[N];
vector<opt> zr, one;
vector<PII> opp[N];
int a[N];
set<int> st;

signed main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin>>n>>q;
	for(int i=1;i<=n;++i)	st.insert(i);
	for(int i=1;i<=q;++i){
		cin>>op[i].opt;
		if(op[i].opt == 0)	cin>>op[i].l>>op[i].r>>op[i].type;
		else	cin>>op[i].x;
		op[i].idx = i;
		if(op[i].opt == 0 && op[i].type == 0)	zr.pb(op[i]);
		if(op[i].opt == 0 && op[i].type == 1)	one.pb(op[i]);
	}
	int idx = 0;
//	cerr<<"QAQ"<<endl;
	for(opt x : zr){
		int p = *st.lower_bound(x.l);
		// cout<<"###"<<x.opt<<" "<<x.l<<" "<<x.r<<" "<<x.type<<"###"<<endl;
		while(p <= x.r){
			// cout<<p<<endl;
			chgd[p] = true;
			bl[++idx] = x.idx, update(root[idx], root[idx-1], 1, n, p, 1);
			opp[x.idx].pb(mk(p, 0));
			st.erase(p);
			if(st.empty())	break;
			p = *st.lower_bound(p);
		}
		r[x.idx] = idx;
	}
	for(int i=1;i<=q;++i)	r[i] = max(r[i], r[i-1]);
//	for(int i=1;i<=q;++i)	cout<<r[i]<<" ";
//	cout<<endl;
	int p = *st.begin();
	while(true){
		bl[++idx] = q+1, update(root[idx], root[idx-1], 1, n, p, 1), st.erase(p);
		if(st.empty())	break;
		p = *st.begin();
	}
//	cerr<<"QAQ"<<endl;
	for(opt &x : one){
		int l = r[x.idx], r = n;
		// cout<<"###"<<x.opt<<" "<<x.l<<" "<<x.r<<" "<<x.type<<"###"<<endl;
		while(l < r){
			int mid = l+r>>1;
			if(query(root[mid], 1, n, x.l, x.r) >= x.r - x.l)	r = mid;
			else	l = mid+1;
		}
		// cout<<l<<" "<<bl[l]<<endl;
		opp[max(x.idx, bl[l])].pb(mk(x.l, x.r));
	}
	for(int i=1;i<=n;++i)	st.insert(i);
	memset(a, -1, sizeof(a));
	// for(int i=1;i<=q;++i){
	// 	cout<<"###"<<i<<"###"<<endl;
	// 	for(PII x : opp[i])
	// 		cout<<x.fi<<" "<<x.se<<endl;
	// }
	for(int i=1;i<=q;++i){
		for(PII x : opp[i])
			if(x.se == 0)	st.erase(x.fi), a[x.fi] = 0;
		for(PII x : opp[i])
			if(x.se != 0)	a[*st.lower_bound(x.fi)] = 1;
		if(op[i].opt == 1)
			if(a[op[i].x] != -1)	cout<<a[op[i].x]<<endl;
			else	cout<<"?"<<endl;
	}
	return 0;
}
