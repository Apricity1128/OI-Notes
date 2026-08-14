#include<bits/stdc++.h>
#define ll long long
#define IOS ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define file(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define inf 0x3f3f3f3f
using namespace std;
ll x,y,u,v,m;
inline ll ksm(ll a,ll k){
	ll res = 1;
	while(k){
		if(k & 1)res = res * a % m;
		a = a * a % m;
		k >>= 1;
	}
	return res;
}
int main(){
	IOS;
	cin >> x >> u >> m;
	cout << ksm(x,u%(m-1)) <<' ' << ksm(x,u)%m<< endl;
	return 0;
}

