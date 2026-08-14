#include<iostream>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<bitset>
#include<random>
#include<cmath>
#include<ctime>
#include<queue>
#include<map>
#include<set>
#include<assert.h>

#define int long long
#define fi first
#define se second
#define max Max
#define min Min
#define abs Abs
#define lc (x<<1)
#define rc (x<<1|1)
#define mid ((l+r)>>1)
#define pb(x) push_back(x)
#define lowbit(x) ((x)&(-(x)))
#define fan(x) ((((x)-1)^1)+1)
#define mp(x,y) make_pair(x,y)
#define clr(f,n) memset(f,0,sizeof(int)*(n))
#define cpy(f,g,n) memcpy(f,g,sizeof(int)*(n))
#define SZ(x) ((int)(x.size()))
#define INF 0x3f3f3f3f

using namespace std;

inline int read()
{
	int ans=0,f=1;
	char c=getchar();
	while(c>'9'||c<'0'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){ans=(ans<<1)+(ans<<3)+c-'0';c=getchar();}
	return ans*f;
}

inline void write(int x)
{
	if(x<0) putchar('-'),x=-x;
	if(x/10) write(x/10);
	putchar((char)(x%10)+'0');
}

template<typename T>inline T Abs(T a){return a>0?a:-a;};
template<typename T,typename TT>inline T Min(T a,TT b){return a<b?a:b;}
template<typename T,typename TT> inline T Max(T a,TT b){return a<b?b:a;}

const int N=1e5+5,mod=998244353;
int n,m,k,f[31][N],g[2][N],jc[N],inv[N];

inline int q_pow(int a,int b)
{
	int c=1;
	while(b)
	{
		if(b&1) c=a*c%mod;
		a=a*a%mod;b>>=1;
	}
	return c;
}

inline void init(int x)
{
	jc[0]=1;
	for(int i=1;i<=x;++i)
		jc[i]=jc[i-1]*i%mod;
	inv[x]=q_pow(jc[x],mod-2);
	for(int i=x-1;i>=0;--i)
		inv[i]=inv[i+1]*(i+1)%mod;
}

inline int C(int n,int m)
{
	return n<m?0:jc[n]*inv[m]%mod*inv[n-m]%mod;
}

signed main()
{
	freopen("divide.in","r",stdin);
	freopen("divide.out","w",stdout);
	n=read();k=read();m=read();
	init(n);
	for(int i=1;i<=n;++i)
		for(int j=0;i*(j+1)<=n;++j)
			f[0][i]=(f[0][i]+C(n-i*(j+1)+j,j))%mod;
	for(int i=1;i<=n;++i)
		f[0][i]=(f[0][i]-f[0][i+1]+mod)%mod;
	for(int i=1;i<30;++i)
		for(int j=1;j<=m;++j)
		{
			if(!f[i-1][j]) continue;
			for(int k=1;j*k<=m;++k)
				f[i][j*k]=(f[i][j*k]+f[i-1][j]*f[i-1][k])%mod;
		}
	int now=0;g[0][1]=1;
	for(int i=0;i<30;++i)
		if((k>>i)&1)
		{
			k-=(1<<i);
			for(int j=1;j<=m;++j)
				g[now^1][j]=0;
			for(int j=1;j<=m;++j)
			{
				if(!g[now][j]) continue;
				for(int k=1;j*k<=m;++k)
					g[now^1][j*k]=(g[now^1][j*k]+g[now][j]*f[i][k])%mod;
			}
			now^=1;
		}
	assert(k==0);
	int ans=0;
	for(int i=1;i<=m;++i)
		ans=(ans+g[now][i])%mod;
	write(ans);
	return 0;
}
