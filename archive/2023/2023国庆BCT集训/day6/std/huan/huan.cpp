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
int n,m;
double p,f[maxn],g[maxn],h[maxn],hh[maxn];
signed main()
{
	freopen("huan.in","r",stdin);
	freopen("huan.out","w",stdout);
	n = read(),m = read();
	int pp = read();
	p = 1.0 * pp/100000;
	for(int i=1;i<=n;++i) f[i] = p * (f[i-1] + 1);//lian xu de shu dui de ge shu de qi wang
	for(int i=1;i<=n;++i) g[i] = g[i-1] + f[i];
	h[0] = m;
	for(int i=1;i<=n;++i) h[i] = h[i-1] * p;
	hh[0] = h[0];
	for(int i=1;i<=n;++i) hh[i] = hh[i-1] + h[i];
	//f[i-1] 
	//p   (p - p^2) + 4p^2
	//p * (2f[i-1] + 1)
	//0.5 * 1 + 0.5 * 4 = 2.5
	double ans = 0;
	//f[x+m+1] = (f[x]+1)*p + m * p
	//f[x+m+2] = (f[x+m+1]+1)*p = ((f[x] + 1 + m) * p + 1) * p = m * p^2 + (f[x+1]+1)*p
	for(int i=1;i<=n-m+1;++i){
		//i~i+m-1放1
		double sum = p * 2 * g[n-m-1] + p * (n - m);
		//i+m ~ n  n - i + 1 ge shu zi
		if(i != n - m + 1)
			sum += 2 * p * hh[n - i - m];
		sum += 2 * m * f[i-1] + m * m;//zhong jian de dong xi
		//printf("%.7lf   ",sum);
		ans = max(ans,sum);
	}
	printf("%.7lf",ans);
	//0.5 * 4 + 0.25 * 9 + 0.25 * 1 = 0.5 * 18 = 4.5
	//0.25 * (1 + 2 + 4 + 9) = 4
	//0.48*4+0.16*9+0.36*1
}