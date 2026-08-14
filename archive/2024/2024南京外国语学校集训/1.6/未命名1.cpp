#include<bits/stdc++.h>
#define ll long long
using namespace std;
int read()
{
	char c;
	int w=1;
	while((c=getchar())>'9'||c<'0')if(c=='-')w=-1;
	int ans=c-'0';
	while((c=getchar())>='0'&&c<='9')ans=(ans<<1)+(ans<<3)+c-'0';
	return ans*w;
}
int n;
const int xx=2e5+5;
struct node
{
	int next,to;
}e[xx<<1];
int cnt;
int h[xx];
void add(int x,int y)
{
	cnt++;
	e[cnt].next=h[x];
	h[x]=cnt;
	e[cnt].to=y;
}
int f[xx],top[xx],size[xx],son[xx],dep[xx];
ll dp[xx],sig[xx],val[xx];
void dfs(int x,int y)
{
	dep[x]=dep[y]+1;
	f[x]=y;
	size[x]=1;
	int maxx=-1;
	ll sum=1e18;
	for(int i=h[x];i;i=e[i].next)
	{
		if(e[i].to==y)continue;
		dfs(e[i].to,x);
		if(sum==1e18)sum=0;
		sum+=dp[e[i].to];
		size[x]+=size[e[i].to];
		if(maxx<size[e[i].to])maxx=size[e[i].to],son[x]=e[i].to;
	}
	sig[x]=sum;
	dp[x]=min(val[x],sum);
}
int dfx[xx],id[xx],cst;
void dfss(int x,int y)
{
	top[x]=y;
	dfx[x]=++cst;
	id[cst]=x;
	if(!son[x])return;
	dfss(son[x],y);
	for(int i=h[x];i;i=e[i].next)
	{
		if(e[i].to==f[x]||e[i].to==son[x])continue;
		dfss(e[i].to,e[i].to);
	}
}
ll ad[xx<<2],minv[xx<<2];//minv??val-sigma
void update(int k)//???????????,?????????
{
	if(minv[k<<1]<minv[k<<1|1])minv[k]=minv[k<<1];//????dfx???? 
	else minv[k]=minv[k<<1|1];
}
void pd(int k)
{
	if(!ad[k])return;
	ad[k<<1]+=ad[k];
	minv[k<<1]-=ad[k];
	ad[k<<1|1]+=ad[k];
	minv[k<<1|1]-=ad[k];
	ad[k]=0;
}
ll ask(int k,int l,int r,int x)//??????sigma?
{
	if(l==r)return ad[k];
	pd(k);
	int mid=l+r>>1;
	if(x<=mid)return ask(k<<1,l,mid,x);
	else return ask(k<<1|1,mid+1,r,x);
}
void build(int k,int l,int r)
{
	if(l==r)return ad[k]=sig[id[l]],minv[k]=val[id[l]]-ad[k],void();//minn
	int mid=l+r>>1;
	build(k<<1,l,mid);
	build(k<<1|1,mid+1,r);
	update(k);
}
ll askp(int k,int l,int r,int x)
{
	if(l==r)return minv[k];
	pd(k);int mid=l+r>>1;
	if(x<=mid)return askp(k<<1,l,mid,x);
	return askp(k<<1|1,mid+1,r,x);
}
void change(int k,int l,int r,int x,int y,int z)
{
	if(x>y)return;
	if(x<=l&&r<=y)return ad[k]+=z,minv[k]-=z,void();
	pd(k);int mid=l+r>>1;
	if(x<=mid)change(k<<1,l,mid,x,y,z);
	if(mid<y)change(k<<1|1,mid+1,r,x,y,z);
	update(k);
}
void change(int k,int l,int r,int x)
{
	if(l==r)return minv[k]=val[id[l]]-ad[k],void();
	pd(k);int mid=l+r>>1;
	if(x<=mid)change(k<<1,l,mid,x);
	else change(k<<1|1,mid+1,r,x);
	update(k);
}
int erf(int k,int l,int r,int x,int y,ll z)
{
	if(x<=l&&r<=y)
	{
		if(minv[k]>z)return l-1;
	}
	if(l==r)return l;
	pd(k);
	int mid=l+r>>1;
	if(mid<x)return erf(k<<1|1,mid+1,r,x,y,z);
	if(y<=mid)return erf(k<<1,l,mid,x,y,z);
	int s=erf(k<<1|1,mid+1,r,x,y,z);
	if(s!=mid)return s;
	return erf(k<<1,l,mid,x,y,z);
}
void jump(int x,ll y)
{
	if(!x||!y||y<0)return;
	int s=erf(1,1,n,dfx[top[x]],dfx[x],y);
	if(s!=dfx[top[x]]-1)//????????????y???????? 
	{
		ll p=askp(1,1,n,s);
		change(1,1,n,s,dfx[x],y);
		jump(f[id[s]],p);
	}
	else 
	{
		change(1,1,n,dfx[top[x]],dfx[x],y);
		jump(f[top[x]],y);
	}
}
signed main(){
//	freopen("a.in","r",stdin);
//	freopen("a.out","w",stdout);
	n=read();
	for(int i=1;i<=n;i++)val[i]=read();
	for(int i=1;i<n;i++)
	{
		int a,b;
		a=read();
		b=read();
		add(a,b);
		add(b,a);
	}
	dfs(1,0);
	dfss(1,1);
	build(1,1,n);
	int m=read();
	for(int i=1;i<=m;i++)
	{
		char s;
		while((s=getchar())!='Q'&&s!='C');
		if(s=='Q')
		{
			int a=read();
			cout<<min(val[a],ask(1,1,n,dfx[a]))<<"\n";
		}
		else
		{
			int a,b;
			a=read();
			b=read();
			ll s=ask(1,1,n,dfx[a])-val[a];//????????,??sigma,???val 
			val[a]+=b;
			change(1,1,n,dfx[a]);
			jump(f[a],min(1ll*b,s));
		}
	}
	return 0;
}
