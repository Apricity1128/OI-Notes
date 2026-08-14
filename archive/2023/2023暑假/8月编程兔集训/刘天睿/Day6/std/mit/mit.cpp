#include<bits/stdc++.h>
using namespace std;
#define int long long
int read(){
    int x=0,f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
	    if(c=='-') f=-1;
	    c=getchar();
    }
    while(c>='0'&&c<='9'){
	    x=x*10+c-'0';
	    c=getchar();
    }
    return x*f;
}
const int maxn = 500005;
int mod;
int f[maxn],g[maxn],h[maxn];
int ksm(int x,int y){
	int ans = 1;
	while(y){
		if(y&1) ans *= x,ans %= mod;
		x *= x,x %= mod,y >>= 1;
	}
	return ans;
}
signed main()
{
	freopen("mit.in","r",stdin);
	freopen("mit.out","w",stdout);
	int n = read(); mod = read();
	int x = 1,m = n;
	while(m > 4){
		m -= 3;
		x *= 3;
		x %= mod;
	}	
	x *= m; x %= mod;
	f[1] = f[0] = 1;
	g[1] = 2,g[0] = 1;
	h[1] = f[0] * 2 + f[1];
	for(int i=2;i<=n;++i){
		f[i] = h[i - 1] * ksm(i,mod-2) % mod;
		g[i] = g[i-1] + f[i];
		h[i] = h[i-1] + g[i];
		g[i] %= mod;
		h[i] %= mod;
	}
	printf("%lld\n%lld\n",x,f[n]);
}