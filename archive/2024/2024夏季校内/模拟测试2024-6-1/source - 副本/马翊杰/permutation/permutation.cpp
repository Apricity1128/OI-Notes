#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int mod=1e9+7;
const int N=1e5+5;
ll a,b,c,d;
int t;
ll gcd(ll x,ll y)
{
	if(x==0||y==0) return x+y;
	while(x^=y^=x^=y%=x);
	return y;
}
int main()
{
	freopen("permutation.in","r",stdin);
	freopen("permutation.out","w",stdout);
	scanf("%d",&t);
	while(t--)
	{
		scanf("%lld%lld%lld%lld",&a,&b,&c,&d);
		if(a>c)
		{
			swap(a,c);
			swap(b,d);
		}
		ll ans=1;
		if(a<=c&&b>=d)
		{
			for(int i=c;i<=d;i++)
			{
				ans=(ans*i)%mod;
			}
			printf("%lld\n",ans);
			continue;
		}
		if(c<=b)
		{
			for(int i=c;i<=d;i++)
			{
				ans=(ans*i)%mod;
			}
			int c2=c,b2=b;
			b=c2-1;
			c=b2+1;
		}
		ll sum1=1,sum2=1;
		for(int i=a;i<=b;i++) sum1*=i;
		for(int i=c;i<=d;i++) sum2*=i;
		ans=(ans*gcd(sum1,sum2))%mod;
		printf("%lld\n",ans);
	}
	return 0;
}
/*
6
6 9 2 2 5 7
2 3
6 5
6 4
6 1
2 4
*/
