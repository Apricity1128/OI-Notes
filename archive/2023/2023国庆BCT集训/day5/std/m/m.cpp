#include<bits/stdc++.h>
using namespace std;
#define int long long
int read(){
	int x = 0; char c = getchar(); int f = 1;
	while(c < '0' || c > '9'){
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		x = x * 10 + c - '0';
		c = getchar();
	}
	return x * f;
}
const int maxn = 1000005;
int a[maxn],sum[maxn];
const int mod = 998244353;//
int ksm(int x,int y){
	int ans = 1;
	while(y){
		if(y&1) ans *= x,ans %= mod;
		x *= x,x %= mod,y>>=1;
	}
	return ans;
}
int pr[maxn],sf[maxn];
signed main()
{
	freopen("m.in","r",stdin);
	freopen("m.out","w",stdout);
	int n = read(),p = read();
	for(int i=1;i<=n;++i) a[i] = read(),sum[i] = sum[i-1] + a[i],sum[i] %= mod;
	int fm = ksm(sum[n],mod - 2);
	fm *= fm,fm %= mod;
	if(p == 1)
	{
		int ans = 0;
		for(int i=1;i<n;++i){
			ans += sum[i] * (sum[n] - sum[i]) * 2;
			ans %= mod;
		}
		ans *= fm,ans %= mod;
		printf("%lld\n",ans);
	}
	else{
		//meijv x he y
		int ans = 0;
		for(int i=1;i<=n;++i) pr[i] = pr[i-1] + sum[i],pr[i] %= mod;
		for(int i=n;i>=1;--i) sf[i] = sf[i+1] + sum[n] - sum[i-1],sf[i] %= mod;
		for(int i=1;i<n;++i){
			int x = i;
			ans += sum[x] * ( (n - x) * sum[n] % mod - (pr[n-1] - pr[x-1])) % mod;
			ans += (sum[n] - sum[x]) * pr[x-1] % mod;
		//	for(int j=1;j<i;++j) ans += sum[j] * (sum[n] - sum[x]);
		//	for(int j=i;j<n;++j) ans += sum[x] * (sum[n] - sum[j]);
			ans %= mod;
		}//1 3 6 10  1 3 6 10  10 18 18 10
		//(x,y) <= x >=(y+1) sum[x] * (sum[n] - sum[y])
		//(sum[n] - sum[x])
		ans *= 2,ans %= mod;
	//	printf("%lld\n",ans);
		ans *= fm,ans %= mod;
	// (1 + 1 + ... + 1)^2
	// (x~y)  sum[x] * (sum[n] - sum[y])
		printf("%lld\n",ans);
	}
}