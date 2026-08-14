#include <bits/stdc++.h>
#define int __int128
#define ll int

#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("ex_B3.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N = 5e5 + 10;
int n, k;
ll w[N],s;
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
signed main(){
	fil();
	n=read(),k=read();
	int tot=0;
	int l=read(),r=read();
	for(int i = 1; i <= n; ++ i){
		w[i]=read();tot+=w[i];
	}
	sort(w + 1, w + n + 1);
	priority_queue<node> q;
	ll sum = 0;
	for(int i=1;i<n-r;i++) sum+=w[i];
	for(int i = n-r; i <= n-l; ++ i){
		sum += w[i];
		q.push(node(sum, i, n+1, n+1));
	}
	ll ans=0;
	while(k--){
		auto p = q.top();
		q.pop();
		ans+=(tot-(p.val));
		if(p.y+1<p.z){
			
		}
		
	}
	long long t=ans;
	cout<<t<<endl;
	return 0;
}
