#include<iostream>
#include<cstdio>
#include<cmath>
using namespace std;
const int N=1000005;
int m,n,a[N],ans;
int main()
{
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>m>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	int l=1,r=m;
	for(int i=1;i<=n;i++)
	{
		if(abs(r-a[i])<=abs(a[i]-l))ans+=abs(r-a[i]),r=a[i];
		else ans+=abs(l-a[i]),l=a[i];
	}
	cout<<ans<<"\n";
	return 0;
}
