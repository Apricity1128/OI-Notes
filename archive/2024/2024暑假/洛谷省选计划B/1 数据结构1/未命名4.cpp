#include <bits/stdc++.h>
using namespace std;

#define int long long
#define mid (l+r>>1)

const int INF = 0x7f7f7f7f;

int n,r,q,a[100005],ans;
int ee,h[100005],nex[100005<<1],to[100005<<1];
int cnt,dfn[100005],dep[100005],siz[100005];
int p[100005];
int root[100005];
struct hjtree{
	int l,r,mn;
}t[100005<<6];

void addedge(int x,int y)
{
	nex[++ee] = h[x];
	to[ee] = y;
	h[x] = ee;
}

void dfs(int x,int pre)
{
	dep[x] = dep[pre]+1;
	dfn[x] = ++cnt;
	siz[x] = 1;
	for(int i=h[x];i;i=nex[i])
		if(to[i]!=pre)
		{
			dfs(to[i],x);
			siz[x] += siz[to[i]]; 
		}
}

bool cmp(int x,int y)
{
	return dep[x]<dep[y];
}

void build(int &o,int pre,int l,int r,int x,int v)
{
	o = ++cnt;
	t[o] = t[pre];
	if(l==x && r==x)
	{
		t[o].mn = v;
		return;
	}
	if(x<=mid)
		build(t[o].l,t[pre].l,l,mid,x,v);
	else
		build(t[o].r,t[pre].r,mid+1,r,x,v);
	t[o].mn = min(t[t[o].l].mn,t[t[o].r].mn);
}

int query(int o,int l,int r,int ql,int qr)
{
	if(l>=ql && r<=qr)
		return t[o].mn;
	int res=INF;
	if(ql<=mid)
		res = min(res,query(t[o].l,l,mid,ql,qr));
	if(qr>mid)
		res = min(res,query(t[o].r,mid+1,r,ql,qr));
	return res;
}

signed main()
{
	t->mn = INF;
	cin>>n>>r;
	for(int i=1;i<=n;scanf("%lld",a+i),i++);
	for(int i=1,x,y;i<n&&scanf("%lld%lld",&x,&y);i++)
		addedge(x,y), addedge(y,x);
	dfs(r,0);
	for(int i=1;i<=n;i++)
		p[i] = i;
	sort(p+1,p+1+n,cmp);
	cnt = 0;
	for(int i=1;i<=n;i++)
		build(root[dep[p[i]]],root[dep[p[i-1]]],1,n,dfn[p[i]],a[p[i]]);
	cin>>q;
	while(q--)
	{
		int x,k;
		scanf("%lld%lld",&x,&k);
		x = (x+ans)%n+1, k = (k+ans)%n;
		printf("%lld\n",ans=query(root[min(dep[x]+k,dep[p[n]])],1,n,dfn[x],dfn[x]+siz[x]-1));
	}
	
	return 0;
}

