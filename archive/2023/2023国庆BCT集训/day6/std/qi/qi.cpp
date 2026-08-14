#include<cstdio>
#define int long long
int x,f;
int read(){
	x = 0; char c = getchar();
	while(c < '0' || c > '9'){
	//	if(c == '-') f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		x = (x<<3) + (x<<1) + c - '0';
		c = getchar();
	}
	return x * f;
}
const int maxn = 55;
int a[maxn];
signed main()
{
	freopen("2.in","r",stdin);
	freopen("2.out","w",stdout);
	int t = read();
	int n,ans,qwq,i,x,j;
	while(t != 0){
		--t;
		n = read();
		for(i=1;i<=n;++i){
			x = read();
			for(j=1;j<=35;++j){
				a[j] += x % 3;
				x /= 3;
			}
		}
		ans = 0;
		qwq = 1;
		for(i=1;i<=35;++i){
			a[i] %= 3;
			if(a[i] == 2) ans += qwq;
			if(a[i] == 1) ans += (qwq<<1);
			qwq += (qwq<<1);
			a[i] = 0;
		}
		printf("%lld\n",ans);
	}
}