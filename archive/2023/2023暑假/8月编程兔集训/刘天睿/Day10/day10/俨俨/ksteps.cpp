#include<bits/stdc++.h>
#define rep(x,a,b) for(int x=(a);x<=(b);++x)
#define rop(x,a,b) for(int x=(a);x<(b);++x)
#define per(x,a,b) for(int x=(a);x>=(b);--x)
using namespace std;
int n, x, a[100005], f[100005];
int main() {
	scanf("%d", &n);
	rep(i, 1, n) {
		scanf("%d", &x);
		a[x]++; 
	}
	rep(i, 1, 100000) {
		f[i] += a[i];
		rep(j, 2, 100000) {
			if(i * j > 100000) break;
			f[i * j] = max(f[i * j], f[i]);
		}
	}
	int as = 0;
	rep(i, 1, 100000) as = max(as, f[i]);
	cout << as << endl;
	return 0;
}

