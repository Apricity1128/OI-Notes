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

const int N = 110;
int n;
ll k, a[N], ans, cnt[N], now;
vector <pair<ll, int> > p;
int main(){
	freopen("bamboo.in","r",stdin);
	freopen("bamboo.out","w",stdout);
	read(n); read(k); 
//	cerr << now << endl;
	for (int i = 1; i <= n; i++){
		read(a[i]);
		k += a[i];
	}
	sort(a + 1, a + n + 1);
	for (int t = 1; t <= n; t++){
		for (ll i = 1, nxt = 0; i <= a[t]; i = nxt + 1){
			nxt = a[t] / (a[t] / i);
			p.push_back(mr(i, t));
			if (nxt != i) p.push_back(mr(nxt, t));
		}
	}
	sort(p.begin(), p.end());
	for (unsigned i = 0; i < p.size();){
		ll tmp = p[i].first, nxt;
		while (i < p.size() && p[i].first == tmp){
			now = now - cnt[p[i].second];
			cnt[p[i].second] = a[p[i].second] / p[i].first + (a[p[i].second] % p[i].first != 0);
			now = now + cnt[p[i].second];
			i++;
		}
		if (i < p.size()) nxt = p[i].first; else nxt = a[n] + 1;
		ll ok = min(k / now, nxt - 1);
		if (ok >= tmp) ans = max(ans, ok);  
	}
	ll now = n, tmp = k / now;
	if (tmp > a[n]) ans = tmp;
	printf("%lld\n", ans);
	return 0;
}
