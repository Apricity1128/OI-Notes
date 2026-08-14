#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<string>
#include<cmath>
using namespace std;

int read(){
	char c = getchar(); int f = 1, a = 0;
	while(c != '-' && (c > '9' || c < '0'))
		c = getchar();
	if(c == '-')
		f = -1, c = getchar();
	while(c >= '0' && c <= '9')
		a = a * 10 + (c - '0'), c = getchar();
	return f * a;
}
const int N = 500010;
struct node{
	int l, r, tag, sum, zt;
}tre[N * 4];
struct node2{
	int l, r, vis;
}askq[N]; int h = 0, t = 0;
void pushup(int p){
	tre[p].sum = tre[p * 2].sum + tre[p * 2 + 1].sum;
} void pushdown(int p){
	if(tre[p].tag){
		tre[p * 2].sum = 0;
		tre[p * 2 + 1].sum = 0;
		tre[p * 2].zt = 0, tre[p * 2 + 1].zt = 0;
//		tre[p * 2].uk = 0, tre[p * 2 + 1].uk = 0;
		tre[p * 2].tag = 1, tre[p * 2 + 1].tag = 1;
		tre[p].tag = 0;
	} return ;
} void build(int l, int r, int p){
	tre[p].l = l, tre[p].r = r, tre[p].zt = -1;
	if(l == r){
		tre[p].sum = 1;
		tre[p].tag = 0; return ;
	} int mid = ((l + r) >> 1);
	build(l, mid, p * 2);
	build(mid + 1, r, p * 2 + 1);
	pushup(p); return ;
} void update_0(int l, int r, int p){
	if(l <= tre[p].l && tre[p].r <= r){
		tre[p].zt = 0;
		tre[p].sum = 0;
		tre[p].tag = 1; return ;
	} pushdown(p); int mid = ((tre[p].l + tre[p].r) >> 1);
	if(l <= mid) update_0(l, r, p * 2);
	if(mid < r)  update_0(l, r, p * 2 + 1);
	pushup(p); if(tre[p].sum == 0) tre[p].zt = 0; return ;
} int query(int l, int r, int p){
	if(l <= tre[p].l && tre[p].r <= r){
		return tre[p].sum;
	} pushdown(p); int mid = ((tre[p].l + tre[p].r) >> 1), sum = 0;
	if(l <= mid) sum += query(l, r, p * 2);
	if(mid < r)  sum += query(l, r, p * 2 + 1);
	pushup(p); return sum;
} void update_1(int l, int r, int p){
//	cout << "???" << p << '\n';
	if(tre[p].l == tre[p].r && tre[p].zt == -1){
//		cout << "OK" << tre[p].l << '\n';
		tre[p].sum = 0;
		tre[p].zt = 1; return ;
	} pushdown(p); int mid = ((tre[p].l + tre[p].r) >> 1); 
	if(l <= mid && tre[p * 2].zt == -1) update_1(l, r, p * 2);
	if(mid < r && tre[p * 2 + 1].zt == -1) update_1(l, r, p * 2 + 1); 
	pushup(p); return ;
} int ask(int l, int r, int p){
//	cout << "!!" << p << '\n';
	if(tre[p].l == tre[p].r){
		return tre[p].zt;
	} pushdown(p); int mid = ((tre[p].l + tre[p].r) >> 1);
	if(l <= mid) return ask(l, r, p * 2);
	else if(mid < r)  return ask(l, r, p * 2 + 1);
}
int main(){
	freopen("machine.in", "r", stdin);
	freopen("machine.out", "w", stdout);
	int n = read(), q = read();
	build(1, n, 1);
//	for(int i = 1; i <= n; i++){
//		int z = ask(i, i, 1);
//		cout << z << ' ';
//	} cout << '\n';
	while(q--){
		int op = read();
		if(op){
//			cout << "left:" << t - h << '\n';
//			for(int i = h; i < t; i++){
//				cout << askq[i].l << ' ' << askq[i].r << ' ' << askq[i].vis << '\n';
//			}
			int x = read(); int z = ask(x, x, 1);
			if(z == -1){
				cout << "?\n";
			} else cout << z << '\n';
		} else{
			int l = read(), r = read(), x = read();
			if(x == 0){
				update_0(l, r, 1);
//				for(int i = 1; i <= n; i++){
//					cout << query(i, i, 1) << ' ';
//				} cout << '\n';
//				for(int i = 1; i <= n; i++){
//					int z = ask(i, i, 1);
//					cout << z << ' ';
//				} cout << '\n';
				bool f = 1;
				while(f && h < t){
					f = 0;
					for(int i = h; i < t; i++){
						if(askq[i].vis){
//							cout << "!!!" << query(askq[i].l, askq[i].r, 1) << '\n';
							if(query(askq[i].l, askq[i].r, 1) == 1){
								update_1(askq[i].l, askq[i].r, 1);
								askq[i].vis = 0;
								f = 1;
							}
						}
					} while(!askq[h].vis && h < t){
						h++;
					}
				}
			} else{
//				cout << "!!!" << query(l, r, 1) << '\n';
				if(query(l, r, 1) == 1){
					update_1(l, r, 1);
					bool f = 1;
					while(f && h < t){
						f = 0;
						for(int i = h; i < t; i++){
							if(askq[i].vis){
//								cout << "!!!" << query(askq[i].l, askq[i].r, 1) << '\n';
								if(query(askq[i].l, askq[i].r, 1) == 1){
									update_1(askq[i].l, askq[i].r, 1);
									askq[i].vis = 0;
									f = 1;
								}
							}
						} while(!askq[h].vis && h < t){
							h++;
						}
					}
				} else{
					askq[t].vis = 1, askq[t].l = l, askq[t++].r = r;
				}
			}
//			for(int i = 1; i <= n; i++){
//				int z = ask(i, i, 1);
//				if(z == -1){
//					cout << "? ";
//				} else cout << z << ' ';
//			} cout << '\n';
		}
	}
	return 0;
}
/*
6 9
0 4 5 0
1 5
1 6
0 4 6 1
1 6
0 2 5 1
0 2 2 0
1 3
1 2
*/ 
