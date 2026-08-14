#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=105;
int n;
ll m;
ll a[N];
bool check(ll k)
{
	ll ans=0;
	for(int i=1;i<=n;++i)
	{
		ll t=(a[i]-1)/k+1;
		ans=ans+(k*t-a[i]);
	//	cout<<(k*t-a[i])<<" ";
	}
//	cout<<endl;
//	cout<<k<<" "<<ans<<endl;
	if(ans>m) return 0;
	return 1;
}
int main()
{
	freopen("bamboo.in","r",stdin);
	freopen("bamboo.out","w",stdout);
	scanf("%d%lld",&n,&m);
	for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
	for(int i=1;i<=n;i++) a[i+n]=(a[i]+a[i+1]);
	sort(a+1,a+1+n);
	ll anss=1;
	if(max(a[n],m)<=100000)
	{
		for(int i=max(m,a[n]);i>=1;i--)
		{
			if(check(i))
			{
				printf("%d\n",i);
				break;
			}
		}
		return 0;
	}
	a[0]=1;
	for(int i=0;i<=2*n;i++)
	{
		ll l=a[i],r=1e12;
	//	int an;
		int fl=0;
		while(l<r)
		{
		//	cout<<l<<" "<<r<<endl;
			ll mid=(l+r+1)>>1;
			if(check(mid))
			{
				fl=1;
				l=mid;
				//an=mid;
			}else r=mid-1;
		}
		if(fl)
		anss=max(anss,l);
	//	cout<<a[i]<<" "<<anss<<endl;
	}
	printf("%lld\n",anss);
/*	for(int i=a[n];i>=1;i--)
	{
		if(check(i)) 
		{
			anss=max(anss,(ll)i);
			break;
		 } 
	}
	printf("%lld\n",anss);*/
	return 0;
} 
