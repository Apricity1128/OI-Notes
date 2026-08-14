#include<iostream>
#include<cstdio>
#include<deque>
using namespace std;
const int N=5e6+10;
#define int long long
int n,m,A,a[N],res,mx[N],mxx[N];
int sum[N],s[N],cnt[N],ss[N],ans;
deque<int> q,q1;
signed main()
{
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m>>A;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=n;i++)
	{
		while(!q.empty()&&q.front()+m-1<i-m+1) q.pop_front();
		while(!q.empty()&&a[q.back()]<a[i]) q.pop_back();
		q.push_back(i); mx[i]=a[q.front()];
		if(i>=m) res+=mx[i]; 
	}
	for(int i=1;i<=n;i++)
	{
		while(!q1.empty()&&q1.front()+m-2<i-m+2) q1.pop_front();
		while(!q1.empty()&&a[q1.back()]<a[i]) q1.pop_back();
		q1.push_back(i); mxx[i]=a[q1.front()];
	}
	for(int i=1;i<=n;i++)
	{
		sum[i]=sum[i-1]+mx[i];
		s[i]=s[i-1]+mxx[i];
		ss[i]=ss[i-1],cnt[i]=cnt[i-1];
		if(mxx[i]<A)ss[i]+=mxx[i],cnt[i]++;
	}
	int tt;
	for(int i=1;i<=n;i++)
	{
		int l=max(i,m),r=min(i+m-2,n);
		if(r<l)continue;
		int tmp=res-(sum[r]-sum[l-1])+s[r]-s[l-1]-(ss[r]-ss[l-1])+(cnt[r]-cnt[l-1])*A;
		if(i>=m)tmp+=max(mxx[i-1],A);
		ans=max(ans,tmp); if(ans==tmp)tt=i;
	}
	ans=max(ans,res+max(mxx[n],A));
	cout<<ans<<endl;
	return 0;
}
