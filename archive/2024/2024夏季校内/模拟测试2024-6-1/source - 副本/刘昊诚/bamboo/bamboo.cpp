#include<iostream>
#include<cstdio>
#include<ctime>
#include<algorithm>
#define int long long
#define CPS CLOCKS_PER_SEC
using namespace std;
int n,m,h[105],b[105];
inline int rd()
{
	int x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f*=-1;c=getchar();}
	while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return x*f;
}
void wt(int x)
{
	if(x<0){putchar('-');x=-x;}
	if(x>9)wt(x/10);
	putchar(x%10+'0');
}
inline bool chk()
{
	int sum=0,mx=0;
	for(int i=1;i<=n;i++)sum+=h[i],mx=max(mx,h[i]);
	int tmp=(m+sum)/n;
	if(tmp>=mx){wt(tmp);return true;}
	return false;
}
signed main()
{
	freopen("bamboo.in","r",stdin);
	freopen("bamboo.out","w",stdout);
	n=rd(),m=rd();
	for(register int i=1;i<=n;i++)h[i]=rd();
	if(chk())return 0;
	int k=1,ans=1,res; sort(h+1,h+1+n);
	while(clock()/CPS<=0.996)
	{
		res=0;k++;
		for(int i=1;i<=n;i++)res+=(h[i]/k+(h[i]%k?1:0))*k-h[i];
		if(res<=m)ans=k;
	}
	wt(ans);
	return 0;
}
