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

const int N = 700010;
struct Node{
	int a, b, c;
}num[N]; 
struct Seg{
	int pl, pr, l, r, mn, tag;
	ll sum;
}T[N * 3];
int place, root, n, p, q, r;
ll total;
bool cmp(Node x, Node y){
	return x.c < y.c;
}
void create(int &p, int l, int r){
	p = ++place;
	T[p].l = l, T[p].r = r;
	T[p].mn = T[p].sum = T[p].tag = 0;
	if (l != r){
		int mid = (l + r) / 2;
		create(T[p].pl, l, mid);
		create(T[p].pr, mid + 1, r); 
	}
}
void upd(int p, int mn){
	T[p].tag = T[p].mn = mn;
	T[p].sum = 1ll * (T[p].r - T[p].l + 1) * mn;
}
void pushtag(int p){
	if (T[p].tag == 0) return;
	upd(T[p].pl, T[p].tag);
	upd(T[p].pr, T[p].tag);
	T[p].tag = 0;
}
void pushup(int p){
	T[p].sum = T[T[p].pl].sum + T[T[p].pr].sum;
	T[p].mn = min(T[T[p].pl].mn, T[T[p].pr].mn);
}
int findmn(int p, int mn){
	if (T[p].mn >= mn) return T[p].r + 1;
	if (T[p].l == T[p].r) return T[p].l;
	if (T[T[p].pl].mn < mn) return findmn(T[p].pl, mn);
		else return findmn(T[p].pr, mn);
}
void modify(int p, int ql, int qr, int mn){
	if (T[p].l == ql && T[p].r == qr){
		upd(p, mn);
		return;
	}
	pushtag(p);
	int mid = (T[p].l + T[p].r) / 2;
	if (mid >= qr) modify(T[p].pl, ql, qr, mn);
		else if (mid < ql) modify(T[p].pr, ql, qr, mn);
		else {
			modify(T[p].pl, ql, mid, mn);
			modify(T[p].pr, mid + 1, qr, mn);
		}
	pushup(p);
}
void raw_modify(int ql, int qr, int qm){
	ql = findmn(root, qm);
	if (ql <= qr) modify(root, ql, qr, qm);
}
int main(){
	freopen("card.in", "r", stdin);
	freopen("card.out", "w", stdout);
	read(n); read(p); read(q); read(r);
	for (int i = 1; i <= n; i++){
		read(num[i].a);
		read(num[i].b);
		read(num[i].c);
	}
	sort(num + 1, num + n + 1, cmp);
	create(root, 1, q);
	for (int i = 1; i <= n; i++){
		raw_modify(1, num[i].b, num[i].a);
	}
	ll total = 0;
	int lst = r;
	for (int i = n; i >= 1; i--){
		int now = num[i].c;
		total += T[root].sum * (lst - now);
		lst = now;
		raw_modify(1, num[i].b, p);
		raw_modify(num[i].b + 1, q, num[i].a);
	}
	total += T[root].sum * lst;
	total = 1ll * p * q * r - total;
	printf("%lld\n", total);
    return 0;
}

