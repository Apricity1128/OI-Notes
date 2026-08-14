#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#define int long long
#define bug cout<<"bug\n";
using namespace std;
const int N=110,inf=0x3f3f3f3f3f3f3f3f;
int t,n,m,a[N][N],b[N*N],c[N][N],cnt,tot,ans;
int dx[]={0,0,1,-1};
int dy[]={1,-1,0,0};
signed main()
{
	freopen("water.in","r",stdin);
	freopen("water.out","w",stdout);
	cin.tie(0),cout.tie(0);
	cin>>t;
	while (t--)
	{
		cin>>n>>m;
		cnt=tot=ans=0;
		for (int i=1;i<=n;i++)
		{
			for (int j=1;j<=m;j++) cin>>a[i][j],b[++cnt]=a[i][j];
		}
		sort(b+1,b+1+cnt);
		tot=unique(b+1,b+1+cnt)-b-1;
		for (int i=1;i<=n;i++)
		{
			for (int j=1;j<=m;j++) c[i][j]=lower_bound(b+1,b+1+tot,a[i][j])-b;
		}
		for (int x=1;x<=tot;x++)
		{
			for (int i=1;i<=n;i++)
			{
				for (int j=1;j<=m;j++)
				{
					int mn=inf;
					if (c[i][j]==x)
					{
						if (i==1||i==n||j==1||j==m) c[i][j]=-1;
						else
						{
							for (int s=0;s<4;s++)
							{
								int x=dx[s]+i,y=dy[s]+j;
								mn=min(mn,a[x][y]);
							}
						}
						ans+=mn-a[i][j];
					}
				}
			}
		}
		cout<<ans<<"\n";
	}
}

/*

1
3 6
3 3 4 4 4 2
3 1 3 2 1 4
7 3 1 6 4 1

*/
