#include<cstdio>
#include<iostream>
#include<cstring>
#define int long long
using namespace std;
int n,x,y,now,mod;
signed main()
{
	freopen("b.in","r",stdin);
	freopen("b.out","w",stdout);
	cin.tie(0),cout.tie(0);
	cin>>x>>y>>n>>mod;
	for (int i=3;i<=n;i++)
	{
		now=x*y%mod;
		x=y,y=now;
	}
	cout<<now<<"\n";
}
