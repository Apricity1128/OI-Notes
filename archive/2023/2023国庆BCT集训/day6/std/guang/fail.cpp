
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
const int mod = 998244353;
int ksm(int x,int y){
	int ans = 1;
	while(y){
		if(y&1) ans *= x,ans %= mod;
		x *= x,x %= mod,y >>= 1;
	}
	return ans;
}
const int maxn = 3005;
int f[maxn][maxn];
int a[maxn],b[maxn],n;
int jc[maxn],ni[maxn];
int c[maxn][maxn],k;
int ff[maxn],g[maxn];
int jh[maxn][maxn];
int solve(int x){
	//di x wei   qz zuida zhi   qzzdzgeshu   shi fou ka shang jie
	if(x == n){
		if(k == g[n]) return 1;
		return 0;
	}
	int chz = 0,anss = 0;
	for(int i=n;i>=b[x + 1] + 1;--i){
		if(jh[x+1][i]) continue;
		//int noi = ff[x];
		int gg = g[x] + (i>ff[x]);
		//noi = max(noi,gg);
		if(chz == 0) {anss += (k == gg) * jc[n - x - 1] % mod; anss %= mod; if(i > ff[x]) chz ++;continue;}
		if(k >= gg) anss += f[chz][k - gg] * c[n - x - 1][chz] % mod * jc[n - x - 1 - chz] % mod,anss %= mod;
		if(i > ff[x]) chz ++;
	}
	anss += solve(x + 1);
	return anss % mod;
}
signed main()
{
//	freopen("fail.in","r",stdin);
//	freopen("fail.out","w",stdout);
	n = read(); k = read();
	for(int i=1;i<=n;++i) a[i] = read();
	for(int i=1;i<=n;++i) b[i] = read();
	f[1][1] = 1;
	jc[0] = 1;
	for(int i=1;i<=n;++i) jc[i] = jc[i-1] * i,jc[i] %= mod;
	for(int i=1;i<=n;++i) ni[i] = ksm(jc[i],mod-2);
	c[0][0] = 1;
	for(int i=1;i<=n;++i){
		c[i][0] = 1;
		for(int j=1;j<=i;++j) c[i][j] = c[i-1][j] + c[i-1][j-1],c[i][j] %= mod;
	}
	/*for(int i=2;i<=n;++i){
		f[i][1] += jc[i-1];
		for(int j=1;j<=i;++j){
			for(int ii=2;ii<=i;++ii){
				f[i][j] += f[ii - 1][j-1] * c[i-1][ii-1] % mod * jc[i - ii]% mod;
				f[i][j] %= mod;
			}
			printf("%lld    ",f[i][j]);
		}
		printf("\n");
	}*/
	//printf("%lld\n",f[5][2]);
	for(int i=2;i<=n;++i){
		for(int j=1;j<=i;++j)
		f[i][j] = f[i-1][j-1] + (i-1) * f[i-1][j],f[i][j]%=mod;
	}
	for(int i=1;i<=n;++i) ff[i] = max(ff[i-1],b[i]);
	for(int i=1;i<=n;++i){
		if(b[i] > ff[i-1]) g[i] ++;
		g[i] += g[i-1];
	}
	for(int i=1;i<=n;++i){
		for(int j=i+1;j<=n;++j) jh[j][b[i]] = 1;
	}
	int ans = 0;
	if(g[n] == k) ans ++;
	ans -= solve(0);
	for(int i=1;i<=n;++i) b[i] = a[i],ff[i] = g[i] = 0;
	memset(jh,0,sizeof(jh));
	for(int i=1;i<=n;++i) ff[i] = max(ff[i-1],b[i]);
	for(int i=1;i<=n;++i){
		if(b[i] > ff[i-1]) g[i] ++;
		g[i] += g[i-1];
	}
	for(int i=1;i<=n;++i){
		for(int j=i+1;j<=n;++j) jh[j][b[i]] = 1;
	}
	ans += solve(0);
	ans += mod,ans %= mod;
	printf("%lld\n",ans);
}