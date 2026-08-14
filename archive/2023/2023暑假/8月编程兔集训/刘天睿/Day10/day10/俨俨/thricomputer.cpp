#include<bits/stdc++.h>
using namespace std;
struct r_e_d {
	inline int gti() {
		int x = 0, w = 1; char ch = getchar();
		while((ch < '0' || ch > '9') && ch != '-') ch = getchar();
		if(ch == '-') w = -1, ch = getchar();
		while(ch >= '0' && ch <= '9') x = (x << 1) + (x << 3) + (ch ^ 48), ch = getchar();
		return x * w;
	}
}RD;
const int N=6000005;
int hd[N], vr[N], nt[N], vl[N], tt;
int ds[N], x, y, z;
int n, m, vs[N];
queue<int> Q[3];
void push(int x, int y, int z) {
	vr[++tt] = y; vl[tt] = z; nt[tt] = hd[x]; hd[x] = tt; 
}
void bfs(int s) {
	memset(ds, 0x3f, sizeof(ds));
	ds[s] = 0;
	int bj = 0; 
	Q[bj].push(s);
	int t = 0;
	while(t < n) {
		while(Q[bj].size() == 0) bj = (bj + 1) % 3;
		while(Q[bj].size()) {
			int nw = Q[bj].front();
			Q[bj].pop();
			if(vs[nw]) continue;
			vs[nw] = 1;
			++t;
			for(int i = hd[nw]; i; i = nt[i]) {
				if(ds[vr[i]] > ds[nw] + vl[i]) {
					ds[vr[i]] = ds[nw] + vl[i];
					Q[(bj + vl[i]) % 3].push(vr[i]);
				}
			}
		}
	}
}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;i++){
		x = RD.gti();
		y = RD.gti();
		z = RD.gti();
		push(x, y, z);
	}
	bfs(1);
	cout << ds[n] << endl;
	return 0;
}
