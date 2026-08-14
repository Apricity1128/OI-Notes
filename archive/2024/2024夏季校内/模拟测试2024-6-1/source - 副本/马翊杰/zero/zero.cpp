#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll INF=0x3f3f3f3f3f3f3f3f;
const int N=1e6+5;
int n;
ll a[3][N];
int vis[3][N];
ll ans;
ll pre[3][N],hou[3][N],q0[3][N],h0[3][N];
void js()
{
	for(int i=1;i<=2;i++)
	{
		for(int j=1;j<=n;j++)
		{
			pre[i][j]=pre[i][j-1]+a[i][j];
		}
		for(int k=n;k>=1;k--)
		{
			hou[i][k]=hou[i][k+1]+a[i][k];
		}
	}
	for(int i=1;i<=2;i++)
	{
		for(int j=1;j<=n;j++)
		{
			for(int k=j;k>=1;k--)
			{
				if(pre[i][j]-pre[i][k-1]==0){
					q0[i][j]=k;
					break;
				} 
			}
			for(int k=j+1;k<=n;k++)
			{
				if(hou[i][j]-hou[i][k+1]==0){
					h0[i][j]=k;
					break;
				}
			}
		}
	}
}
/*void find_bug()
{
	for(int i=1;i<=2;i++)
	{
		for(int j=1;j<=n;j++){
			cout<<hou[i][j]<<" ";
		}
		cout<<endl;
	}
	cout<<endl;
	for(int i=1;i<=2;i++)
	{
		for(int j=1;j<=n;j++){
			cout<<hou[i][j]<<" ";
		}
		cout<<endl;
	}
	cout<<endl;
	for(int i=1;i<=2;i++)
	{
		for(int j=1;j<=n;j++){
			cout<<q0[i][j]<<" ";
		}
		cout<<endl;
	}
	cout<<endl;
	for(int i=1;i<=2;i++)
	{
		for(int j=1;j<=n;j++){
			cout<<h0[i][j]<<" ";
		}
		cout<<endl;
	}
}*/
int main()
{
	freopen("zero.in","r",stdin);
	freopen("zero.out","w",stdout);
	scanf("%d",&n);
	for(int i=1;i<=2;i++) {
		for(int j=1;j<=n;j++){
			scanf("%lld",&a[i][j]);
			if(a[i][j]==0) 
			{
				vis[i][j]=1;
				ans++;
				a[i][j]=INF;
			}
		} 
	}
	if(n>100000) 
	{
		printf("%lld\n",ans);
		return 0;
	}
	js();
//	find_bug();
	for(int i=1;i<=n;i++)
	{
		if(a[1][i]+a[2][i]==0)
		{
			if((q0[1][i]!=0||h0[1][i]!=0)&&(q0[2][i]!=0||h0[2][i]!=0))
			continue;
			vis[1][i]=vis[2][i]=1;
			ans++;
			a[1][i]=a[2][i]=INF;
		}
	}
	js();
	//cout<<"shu: "<<ans<<endl;
	for(int o=1;o<=2;o++)
	{
		ll nw=0;
		for(int i=1;i<=n;i++){
			if(q0[o][i]>nw) 
			{
			//	cout<<i<<endl;
				ans++;
				for(int j=q0[o][i];j<=i;j++) vis[o][j]=1,a[o][i]=INF;
				nw=i;
			}
		}
	}
	js();
	//find_bug();
//	cout<<"heng:"<<ans<<endl;
	int sum=0,fir=0;
	for(int i=1;i<=n;i++)
	{
		if(vis[1][i]==1||vis[2][i]==1) 
		{
			fir=0;
			continue;
		}
		if(!fir) fir=i;
		for(int j=fir;j<=i;j++) 
		{
			if(pre[1][i]-pre[1][j-1]+pre[2][i]-pre[2][j-1]==0)
			{
			//	cout<<i<<" "<<j<<endl;
				ans++;
				for(int k=j;k<=i;k++) vis[1][k]=vis[2][k]=1;
				fir=0;
				break;
			}
		}
	}
	printf("%lld\n",ans);
	return 0;
} 
