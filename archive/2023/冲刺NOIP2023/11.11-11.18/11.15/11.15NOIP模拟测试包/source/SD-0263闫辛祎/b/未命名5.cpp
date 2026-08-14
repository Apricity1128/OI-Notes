#include<bits/stdc++.h>
#define ll long long
#define IOS ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define file(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define inf 0x3f3f3f3f
using namespace std;
int mod = 10007;
ll f[1000000];
int main(){
	IOS;f[1] = 0,f[2] = 1;
	for(int i = 3;i <= 100000;i ++)f[i] = (f[i-1] + f[i-2]) % mod;
	cout << f[100000] << ' ' << f[99999] << endl;
	return 0;
}

