#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <vector>
// #include <ctime> // 
using namespace std;
typedef long long ll;

ll read() {
	ll x=0, f=1; char ch=getchar();
	while (ch<'0'||ch>'9') {if (ch=='-') f=-1; ch=getchar();}
	while (ch>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48), ch=getchar();
	return x*f;
}

#define N 500010
typedef pair<int,int> pii;
#define fi first
#define se second
#define mp make_pair
int n, q;
vector<pii> itv;
vector<pii>::iterator it;
int b[N], w[N];

// int st, ed; // 

signed main() {
	freopen("machine.in", "r", stdin);
	freopen("machine.out", "w", stdout);
	// st=clock(); // 
	n=read(), q=read();
	while (q--) {
		int t=read();
		if (t==0) {
			int l=read(), r=read(), x=read();
			if (x==0) for (int i=l; i<=r; ++i) b[i]=1;
			if (x==1) itv.push_back(mp(l, r));
		}
		if (t==1) {
			int x=read();
			if (b[x]) {puts("0"); continue;}
			if (w[x]) {puts("1"); continue;}
			for (it=itv.begin(); it!=itv.end(); ++it) {
				pii i=*it;
				if (x<i.fi||x>i.se) continue;
				int cnt=0;
				for (int y=i.fi; y<=i.se; ++y) if (!b[y]) ++cnt;
				if (cnt==1) {
					itv.erase(it);
					w[x]=1, puts("1"); break;
				}
			}
			if (!w[x]) puts("?");
		}
	}
	// ed=clock(); //
	// printf("%.2f", 1.0*(ed-st)/CLOCKS_PER_SEC);
	return 0;
}
