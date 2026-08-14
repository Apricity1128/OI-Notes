#include<bits/stdc++.h>
using namespace std;
#define ll long long
int n,a,b,c;
bool vis[102][102][102];
struct node
{
	int a,b,c;
}B[103];
ll ans=0;
int main()
{
	freopen("card.in","r",stdin);
	freopen("card.out","w",stdout);
	scanf("%d%d%d%d",&n,&a,&b,&c);
	for(int i=1;i<=n;i++) scanf("%d%d%d",&B[i].a,&B[i].b,&B[i].c);
	for(int i=1;i<=a;++i)
	{
		for(int j=1;j<=b;++j)
		{
			for(int k=1;k<=c;++k)
			{
				int fl=0;
				for(int p=1;p<=n;p++) 
				{
					int cnt=(B[p].a<i)+(B[p].b<j)+(B[p].c<k); 
					if(cnt<2) 
					{
						fl=1;
						break;
					}
				}
				if(!fl) ans++;
			}
		}
	}
	printf("%lld\n",ans);
	return 0;
} 
