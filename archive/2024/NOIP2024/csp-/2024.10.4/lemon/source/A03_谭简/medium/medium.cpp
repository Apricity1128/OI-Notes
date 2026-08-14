#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
int T,n,k;
int a[N],a1[N];
int ans;
int change(int l,int r)
{
	int minn=0x3f3f3f3f;
	int len=r-l+1;
	int d;
	if(len%2==0) d=len/2;
	else d=(int)len/2+1;
	for(int i=l;i<=r;i++)
	{
		a[i]=a[d];
	}
}
void dfs(int cnt,int m)

{
	if(cnt==m)
	{/*for(int i=1;i<=n;i++) cout<<a[i]<<' ';
			cout<<endl;*/
		int minn=0x3f3f3f3f;
		for(int i=1;i<=n;i++)
		{
			minn=min(minn,a[i]);
		}
		ans=max(ans,minn);
		return;
	}
	for(int l=1;l<n;l++)
	{
		for(int r=l+1;r<=n;r++)
		{
			
			for(int i=l;i<=r;i++)
			{
				a1[i]=a[i];
			}
			change(l,r);
			dfs(cnt+1,m);
			for(int i=l;i<=r;i++)
			{
				a[i]=a1[i];
			}
		}
	}
}
int main()
{
	freopen("medium.in","r",stdin);
	freopen("medium.out","w",stdout);
	scanf("%d",&T);
	while(T--)
	{
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;i++)
		{
			scanf("%d",&a[i]);
		}
	}
	for(int i=0;i<=k;i++)
	{
		dfs(0,i);
	}
	printf("%d\n",ans);
	return 0;
}
