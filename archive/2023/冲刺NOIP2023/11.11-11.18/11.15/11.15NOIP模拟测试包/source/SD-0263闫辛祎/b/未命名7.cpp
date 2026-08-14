#include<bits/stdc++.h>
#define ll long long
#define IOS ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define file(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define inf 0x3f3f3f3f
using namespace std;
ll x,y,n,m,phi;
struct Matrix{
	ll a[3][3];	
}D,fib;
Matrix operator * (Matrix A,Matrix B){
	Matrix C;
	C.a[1][1] = (A.a[1][1] * B.a[1][1] % phi + A.a[1][2] * B.a[2][1] % phi) % phi;
	C.a[1][2] = (A.a[1][1] * B.a[1][2] % phi + A.a[1][2] * B.a[2][2] % phi) % phi;
	C.a[2][1] = (A.a[2][1] * B.a[1][1] % phi + A.a[2][2] * B.a[2][1] % phi) % phi;
	C.a[2][2] = (A.a[2][1] * B.a[1][2] % phi + A.a[2][2] * B.a[2][2] % phi) % phi;
	return C;
}
inline Matrix Mksm(Matrix A,ll k){
	Matrix res = fib;
	while(k){
		if(k & 1)res = res * A; 
		A = A * A;
		k >>= 1;
	}
	return res;
}
inline ll ksm(ll a,ll k){
	ll res = 1;
	while(k){
		if(k & 1)res = res * a % m;
		a = a * a % m;
		k >>= 1;
	}
	return res;
}
bool flag;
inline bool check(ll x){
	for(int i = 2;i * i <= x;i ++)if(x % i == 0)return 1;
	return 0;
}
inline void getphi(ll x){
	if(!check(x))return phi = m-1,void();
	for(int i = 2;i * i <= x;i ++){
		if(x % i == 0){
			w = 
			while(x % i == 0)
		}
	}
}
int main(){
	file("b");
	IOS;cin >> x >> y >> n >> m;
	getphi(m);
	flag = check(m);
	fib.a[1][1] = fib.a[2][1] = fib.a[2][2] = 0,fib.a[1][2] = 1;
	D.a[1][1] = D.a[1][2] = D.a[2][1] = 1,D.a[2][2] = 0;
	Matrix res = Mksm(D,n-1);
//	cout << res.a[1][1] << ' ' << res.a[1][2] <<endl << res.a[2][1] << ' ' << res.a[2][2] << endl;
	cout << ksm(x,res.a[1][2]+phi*flag) * ksm(y,res.a[1][1]+phi*flag) % m << endl;
	return 0;
}

