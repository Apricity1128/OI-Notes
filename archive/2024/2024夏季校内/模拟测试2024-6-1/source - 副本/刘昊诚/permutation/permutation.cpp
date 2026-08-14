#include<iostream>
#include<cstdio>
#include<bitset>
#define int long long
using namespace std;
const int mod=1e9+7;
const int N=10000000;
bitset<N> is_prime;
int p[N+5],tot;
inline void init()
{
	for(int i=2;i<=N;i++)
	{
		if(!is_prime[i])p[++tot]=i;
		for(int j=1;j<=tot&&i*p[j]<=N;j++)
		{
			is_prime[i*p[j]]=1;
			if(i%p[j]==0)break;
		}
	}
}
int a,b,c,d,num[N+5],mun[N+5];
signed main()
{
	freopen("permutation.in","r",stdin);
	freopen("permutation.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	init();
	int T;cin>>T;
	while(T--)
	{
		for(int i=1;i<=tot;i++)num[i]=mun[i]=0;
		cin>>a>>b>>c>>d;
		for(int t=a;t<=b;t++)
		{
			int x=t;
			for(int i=1;i<=tot;i++)
			{
				if(p[i]*p[i]>x)break;
				while(x%p[i]==0)
				{
					x/=p[i];
					num[i]++;
				}
			}
			if(x!=1)
			{
				for(int i=1;i<=tot;i++)
					if(p[i]==x){num[i]++;break;}
			}
		}
		for(int t=c;t<=d;t++)
		{
			int x=t;
			for(int i=1;i<=tot;i++)
			{
				if(p[i]*p[i]>x)break;
				while(x%p[i]==0)
				{
					x/=p[i];
					mun[i]++;
				}
			}
			if(x!=1)
			{
				for(int i=1;i<=tot;i++)
					if(p[i]==x){mun[i]++;break;}
			}
		}
		int ans=1;
		for(int i=1;i<=tot;i++)
			for(int j=1;j<=min(mun[i],num[i]);j++)
				ans*=p[i],ans%=mod;
		cout<<ans<<"\n";
	}
	return 0;
}
/*
1
22 217 64 232
stdout:
536302639
*/
