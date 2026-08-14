#include <bits/stdc++.h>
using namespace std;
 
const int N = 5e5 + 10;
int n, k;
typedef long long ll;
ll w[N], s;
 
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
 
int main(){
	scanf("%d%d", &n, &k);
	for(int i = 1; i <= n; ++ i){
		scanf("%lld", &w[i]);
	}
	sort(w + 1, w + n + 1);
	priority_queue<node> q;
	ll sum = 0;
	for(int i = 2; i <= 2; ++ i){//[l,r] 在这里改就行
		sum += w[i];
		q.push(node(sum, i, n+1, n+1));
	}
	while(k--){
		auto p = q.top();
		q.pop();
		printf("%lld\n", p.val + s);
		if(p.y + 1 < p.z){
			q.push(node(p.val-w[p.y]+w[p.y+1], p.x, p.y+1, p.z));
		}
		if(p.x >= 1 && p.x + 1 < p.y){
			q.push(node(p.val-w[p.x]+w[p.x+1], p.x-1, p.x+1, p.y));
		}
	}
	return 0;
}
