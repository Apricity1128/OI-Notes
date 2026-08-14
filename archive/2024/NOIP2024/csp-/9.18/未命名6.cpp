#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
 
const int N = 2e5 + 10;
int n, m, k, nn;
 
struct mulst{
	vector<int> g;
	int l, r, sz;
	vector<ll> anss;
	
	struct node{
		ll val;
		int x, y, z;
		bool operator < (const node &y) const {
			return val > y.val;
		}
		node(ll v, int X, int Y, int Z){
			val = v;
			x = X;
			y = Y;
			z = Z;
		}
	};
	priority_queue<node> q;
	void init(){
		sz = g.size();
		sort(g.begin(), g.end());
		anss.push_back(-1);
		ll sum = 0;
		for(int i = 0; i <= sz; ++ i){
			if(l <= i && i <= r){
				q.push(node(sum, i-1, sz, sz));
			}
			if(i != sz){
				sum += g[i];
			}
		}
	}
	ll calc(int kk){
		if(anss.size() >= kk + 1 && anss[kk] != -1){
			return anss[kk];
		}
		if(q.empty()){
			anss.push_back(-1);
			return -1;
		}
		auto p = q.top();
		q.pop();
		anss.push_back(p.val);
		if(p.y + 1 < p.z){
			q.push(node(p.val - g[p.y] + g[p.y+1], p.x, p.y+1, p.z));
		}
		if(p.x >= 0 && p.x + 1 < p.y){
			q.push(node(p.val - g[p.x] + g[p.x+1], p.x-1, p.x+1, p.y));
		}
		return anss[kk];
	}
} s[N], t[N];
bool cmp(mulst x, mulst y){
	return x.anss[2] - x.anss[1] < y.anss[2] - y.anss[1];
}
 
struct state{
	ll val;
	int x, y;
	bool operator < (const state &y) const {
		return val > y.val;
	}
	state(ll v, int X, int Y){
		val = v;
		x = X;
		y = Y;
	}
};
 
int main(){
	bool flg = 1;
	ll sum = 0;
	scanf("%d%d%d", &n, &m, &k);
	for(int i = 1; i <= n; ++ i){
		int a, c;
		scanf("%d%d", &a, &c);
		s[a].g.push_back(c);
	}
	for(int i = 1; i <= m; ++ i){
		scanf("%d%d", &s[i].l, &s[i].r);
		s[i].init();
		if(s[i].calc(1) == -1){
			while(k--){
				puts("-1");
			}
			return 0;
		} else if(s[i].calc(2) != -1){
			t[++nn] = s[i];
		}
		sum += s[i].anss[1];
	}
	sort(t + 1, t + nn + 1, cmp);
	for(int i = 1; i <= nn; ++ i){
		t[i].calc(1);
		t[i].calc(2);
	}
	priority_queue<state> q;
	cout<<sum<<endl;
	q.push(state(sum, 0, 0));
	while(k--){
		if(q.empty()){
			puts("-1");
			continue;
		}
		auto p = q.top();
		printf("%lld\n", p.val);
		q.pop();
		if(p.x && t[p.x].calc(p.y+1) != -1){
			q.push(state(p.val + t[p.x].anss[p.y+1] - t[p.x].anss[p.y], p.x, p.y + 1));
		}
		if(p.x < nn){
			q.push(state(p.val + t[p.x+1].anss[2] - t[p.x+1].anss[1], p.x+1, 2));
		}
		if(p.y == 2 && p.x < nn){
			ll tmp = t[p.x+1].anss[2] - t[p.x+1].anss[1] - (t[p.x].anss[2] - t[p.x].anss[1]);
			q.push(state(p.val + tmp, p.x+1, 2));
		}
	}
	return 0;
}
