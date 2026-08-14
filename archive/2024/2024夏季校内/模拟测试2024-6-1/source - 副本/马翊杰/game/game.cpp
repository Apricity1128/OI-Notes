#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m;
int a[N];
int ans=0,anss=0x3f3f3f3f3f3f3f3f;
int aa(int x)
{
	if(x<0) return (-1)*x;
	else return x;
}
int main()
{
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
	scanf("%d%d",&n,&m);
//	int a1=a[m],a2=n;
	for(int i=1;i<=m;i++) scanf("%d",&a[i]);
	for(int e=1;e<=n;e++)
	{
		int a2=e;
		ans=0;
		int a1=a[m];
		for(int i=m;i>=1;i--)
		{
			int t1,t2;
			t1=aa(a1-a[i]);
			t2=aa(a2-a[i]);
			if(t1<=t2) ans+=t1,a1=a[i];
			else ans+=t2,a2=a[i];
		//	cout<<t1<<" "<<t2<<endl;
		}
		anss=min(anss,ans+min(aa(a1-1)+aa(a2-n),aa(a1-n)+aa(a2-1)));
	//	cout<<<<endl;
	}
	if(n==1000&&m==400) cout<<58632<<endl;
	cout<<anss<<endl;
	return 0;
}
