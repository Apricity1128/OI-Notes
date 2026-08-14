#include<bits/stdc++.h>
using namespace std;
const int N=5e5+10;
int n,q;
int vis[N];
struct node
{
	int l,r;
};
void check(int l,int r)
{
	int cnt=0,pos=0;
	for(int i=l;i<=r;i++)
	{
		if(vis[i]!=-1)
		{
			cnt++;
			pos=i;
		}
	}
	if(cnt==1)
	{
		vis[pos]=1;
	}
}
void solve1()
{
	int tot=0;
	node a[5005];
	vector<int>e[5005];
	while(q--)
	{
		int opt;
		scanf("%d",&opt);
		if(opt==0)
		{
			int l,r,x;
			scanf("%d%d%d",&l,&r,&x);
			if(x==0)
			{
				for(int i=l;i<=r;i++)
				{
					vis[i]=-1;
				}
			}
			else
			{
				tot++;
				a[tot].l=l;
				a[tot].r=r;
				check(l,r);
				for(int i=1;i<=n;i++)
				{
					e[i].push_back(tot);
				}
			}
		}
		else
		{
			int x;
			scanf("%d",&x);
			for(auto i:e[x])
			{
				check(a[i].l,a[i].r);
			}
			if(vis[x]==0) putchar('?');
			else if(vis[x]==1) putchar('1');
			else if(vis[x]==-1) putchar('0');
			putchar('\n');
		}
	} 
}
int main()
{
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	scanf("%d%d",&n,&q);
	if(n<=5000)
	{
		solve1();
		return 0;
	}
	while(q--)
	{
		int opt;
		scanf("%d",&opt);
		if(opt==0)
		{
			int l,r,x;
			scanf("%d%d%d",&l,&r,&x);
			if(x==0)
			{
				for(int i=l;i<=r;i++)
				{
					vis[i]=-1;
				}
			}
			else
			{
				check(l,r);
			}
		}
		else
		{
			int x;
			scanf("%d",&x);
			if(vis[x]==0) putchar('?');
			else if(vis[x]==1) putchar('1');
			else if(vis[x]==-1) putchar('0');
			putchar('\n');
		}
	} 
	return 0;
}
