#include<bits/stdc++.h>
#define ll long long
#define IOS ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define file(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define inf 0x3f3f3f3f
using namespace std;
ll n,s,m,k;
ll a[10000][100],temp[100];
int main(){
	file("a");
	IOS;cin >> n >> s >> m >> k;
	for(int i = 1;i <= n;i ++)cin >> a[0][i];
	ll nw = 1;
	while(1){
		for(int i = 1;i <= n;i ++)temp[i] = a[nw - 1][i];
		swap(temp[s],temp[m]);
		for(int i = 1;i < n;i ++)a[nw][i] = temp[i+1];
		a[nw][n] = temp[1];
		bool f = 0;
		for(int i = 1;i <= n;i ++)if(a[nw][i] != a[0][i]) f = 1; 
		nw ++;
		if(!f)break; 
	}
	nw --;
	k %= nw;
	for(int i = 1;i <= n;i ++)cout << a[k][i] << ' ';
	return 0;
}
