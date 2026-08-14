#include<cstdio>
#include<iostream>
#include<cstring>
#define int long long
using namespace std;
const int N=2e3+10;
int n,a[N],res,s[N];
signed main()
{
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
	cin.tie(0),cout.tie(0);
	cin>>n;
	for (int i=1;i<=n;i++) cin>>a[i];
	for (int i=1;i<=n;i++)
	{
		int ans=a[i];
		int h=1,t=0;
		for (int j=i+1;j<=n;j++) s[++t]=a[j];
		for (int j=1;j<=i-1;j++) s[++t]=a[j];
		while (h<=t)
		{
			if (s[h]<s[t]) t--;
			else h++;
			if (h>t) break;
			if (s[h]<s[t]) ans+=s[t],t--;
			else ans+=s[h],h++;
		}
		res=max(res,ans);
	}
	cout<<res<<"\n";
}

/*

8
1 10 4 5 6 2 9 3

*/
