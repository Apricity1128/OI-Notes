#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+10;
int n;
int a[3][N],su[N],sd[N],st[3][N];
int qry(int l,int r,int t=1,int b=2){
	return st[b][r]-st[t-1][r]-st[b][l-1]+st[t-1][l-1];
}
namespace solve30{
	const int N=3e3+10;
	int f[N][N],mx[N][N];
	void main(){
		int ans=0;
		for(int i=0;i<=n;i++){
			for(int j=0;j<=n;j++){
				if(i==0&&j==0)continue;
				int p=i-1,q=j-1;
				while(su[i]-su[p]&&p>=0)p--;
				while(sd[j]-sd[q]&&q>=0)q--;
				if(p>=0)f[i][j]=max(f[i][j],mx[p][j]+1);
				if(q>=0)f[i][j]=max(f[i][j],mx[i][q]+1);
				if(i==j){
					int l=i;
					while(qry(l,i)&&l>=0)l--;
					if(l-1>=0)f[i][j]=max(f[i][j],mx[l-1][l-1]+1);
				}
				ans=max(ans,f[i][j]);
				mx[i][j]=f[i][j];
				if(i)mx[i][j]=max(mx[i][j],mx[i-1][j]);
				if(j)mx[i][j]=max(mx[i][j],mx[i][j-1]);
			}
		}
		cout<<ans<<endl;
	}
}
signed main(){
	freopen("zero.in","r",stdin);
	freopen("zero.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n;
	for(int i=1;i<=2;i++)
		for(int j=1;j<=n;j++)
			cin>>a[i][j];
	for(int i=1;i<=n;i++)su[i]=su[i-1]+a[1][i];
	for(int i=1;i<=n;i++)sd[i]=sd[i-1]+a[2][i];
	for(int i=1;i<=2;i++)
		for(int j=1;j<=n;j++){
			st[i][j]=st[i-1][j]+st[i][j-1]-st[i-1][j-1]+a[i][j];
		}
	if(n<=1e3)solve30::main();
	else cout<<0<<endl;
	return 0;
}
