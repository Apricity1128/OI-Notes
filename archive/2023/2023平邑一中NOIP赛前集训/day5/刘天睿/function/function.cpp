#include <bits/stdc++.h>
using namespace std;
const int maxn=5e3+5;
int a[maxn],ans[100005];
int f[maxn][maxn];
int st[2][maxn][maxn];
int n,m;
void fil() {
	freopen("function.in","r",stdin);
	freopen("function.out","w",stdout);
}
struct Q{
	int l,r,d,pos;
	bool operator < (const Q & x)const
	{
		return d<x.d;
	}
}q[100005];
signed main()
{
	fil();
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)
		scanf("%d",&a[i]);
	for(int i=1;i<=n;i++)
		f[i][i]=a[i];
	for(int d=2;d<=n;d++)
	{
		int x=__lg(d-1),y=1<<x;
		for(int l=1,r=d;r<=n;l++,r++)
			f[l][r]=f[l][r-y]^f[l+y][r];
	}
	for(int i=1;i<=m;i++)
	{
		scanf("%d%d",&q[i].l,&q[i].r);
		q[i].d=__lg(q[i].r-q[i].l);
		q[i].pos=i;
	}
	sort(q+1,q+1+m);
	for(int i=1;i<=n;i++)
		for(int j=i;j<=n;j++)
			st[0][i][j]=f[i][j];
	int now=1;
	for(int d=0,l,x,y,i=1;d<=__lg(n);d++)
	{
		if(d)
		{
			l=1<<(d-1);
			for(int i=1;i+(1<<d)-1<=n;i++)
				for(int j=i;j+(1<<d)-1<=n;j++)
					st[now^1][i][j]=max(max(st[now][i][j],st[now][i+l][j]),max(st[now][i][j+l],st[now][i+l][j+l]));
		}
		now^=1;
		l=1<<d;
		while(q[i].d==d&&i<=m)
		{
			x=q[i].l,y=q[i].r;
			ans[q[i].pos]=max(max(st[now][x][x],st[now][y-l+1][x]),max(st[now][x][y-l+1],st[now][y-l+1][y-l+1]));
			i++;
		}
	}
	for(int i=1;i<=m;i++)
		printf("%d\n",ans[i]);
}	
