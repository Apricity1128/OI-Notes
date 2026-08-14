#include<bits/stdc++.h>
using namespace std;
const long long N=105;
long long tot,k,a[35][N][N],n,m,Q,ans[N],f[N],last[N];
inline void init()
{
	for(int i=1;i<=32;i++)
		for(int j=1;j<=n;j++)
			for(int k=1;k<=n;k++)
				if(a[i-1][j][k]==1)
					for(int l=1;l<=n;l++)
						a[i][j][l]^=a[i-1][k][l];
}
//???,??2^n???,??????????? 
inline void work()//??
{
	int now=0;//????2???? 
	while(k>0)
	{
		if(k%2==1)//??? 
		{
			for(int i=1;i<=n;i++)last[i]=ans[i],ans[i]=0;//?last???????? 
			for(int i=1;i<=n;i++)
				for(int j=1;j<=n;j++)
					if(a[now][i][j]==1)
					{
						ans[i]=ans[i]^last[j];//??j?i??????????? 
					}
		}
		k=k/2,now++;//??? 
	}
	return ;
}
int main() 
{
	//freopen("magic.in","r",stdin);
	//freopen("magic.out","w",stdout);
	//?????????…… 
	cin>>n>>m>>Q;
	for(int i=1;i<=n;i++)cin>>f[i];
	for(int i=1;i<=m;i++)
	{
		int x,y;
		cin>>x>>y;
		a[0][x][y]=1,a[0][y][x]=1;//?1??y?x???,x?y??? 
	}
	init();//??? 
	for(int i=1;i<=Q;i++)
	{
		cin>>k;
		for(int j=1;j<=n;j++)ans[j]=f[j];//??? 
		work();
		cout<<ans[1]<<endl;//??? 
	}
	return 0;
}
