#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n;
struct node
{
	int id,w;
}a[N];
vector<int> e[N<<1]; 
int cnt[N];
int b[N];
int z;
int ans=0;
bool cmp(node x,node y)
{
	return x.w>y.w;
}
int dfs2(int u,int u_fa)
{
	int mx=b[u];
	for(int i=0;i<e[u].size();++i)
	{
		int v=e[u][i];
		if(v==u_fa) continue;
		if(cnt[v]==0||cnt[u]==0) continue;
		mx=max(mx,dfs2(v,u));
	}
	return mx;
}
void dfs(int u,int u_fa)
{
	for(int i=0;i<e[u].size();++i)
	{
		int v=e[u][i];
		if(v==u_fa) continue;
		if(cnt[v]==0||cnt[u]==0) continue;
		cnt[v]--;
		cnt[u]--;
		z--;
		int p=dfs2(v,u);
		ans+=p;
		ans+=b[u];
	//	cout<<p<<" "<<b[u]<<endl;
	}
}
int main()
{
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	scanf("%d",&n);
	z=n-1;
	for(int i=1;i<=n;++i)
	{
		scanf("%d",&a[i].w);
		b[i]=a[i].w;
		a[i].id=i;	
	}
	sort(a+1,a+n+1,cmp);
	int fl1=0,fl2=0;
	for(int i=1;i<n;++i)
	{
		int x,y;
		scanf("%d%d",&x,&y);
		if(x!=1) fl1=1;
		if(y!=x+1) fl2=1;
		e[x].push_back(y); 
		e[y].push_back(x);
		cnt[x]++;
		cnt[y]++;
	}
	if(fl1==0)
	{
		for(int i=1;i<=n;i++) ans+=a[i].w;
		ans+=b[1]*(n-2);
		printf("%d\n",ans);
		return 0;
	}
	else if(fl2==0)
	{
		int i=1;
		for(int i=1;i<=n;i++) ans+=b[i];
		for(int i=2;i<n;i++) ans+=b[i];
		printf("%d\n",ans);
	//	return 0;
	}
	ans=0;
	int i=1;
	while(z)
	{
		dfs(a[i].id,0);
		i++;
	}
	printf("%d",ans);
	return 0;
}
/*
6
6 9 2 2 5 7
2 3
6 5
6 4
6 1
2 4
*/
