#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
int n;
int a[N],c[N];
bool flag=1;
int solve1()
{
	int maxn=0,pos=1;
	for(int i=2;i<=n;i++)
	{
		c[i]=c[i-1]+a[i]-a[i-1]-1;
		if(maxn<c[i])
		{
			maxn=c[i];
			pos=i;
		}
	}
	return max(0,a[pos]-a[1]-pos);
}
int solve2()
{
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		int maxn=0,minn=0x3f3f3f3f;
		for(int k=1;i+k-1<=n;k++)
		{
			maxn=max(maxn,a[i+k-1]);
			minn=min(minn,a[i+k-1]);
			ans=max(ans,maxn-minn-k);
		}
	}
	return ans;
}
int main()
{
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		if(a[i]<a[i-1]) flag=0;
	}
	if(flag)
	{
		//cout<<1<<endl;
		cout<<solve1()<<'\n';
		return 0;
	}
	if(n<=5000)
	{
		cout<<solve2()<<'\n';
		return 0;
	}
	return 0;
}
