#include<iostream>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<bitset>
#include<cmath>
#include<ctime>
#include<queue>
#include<map>
#include<set>
#include<assert.h>

#define fi first
#define se second
#define max Max
#define min Min
#define abs Abs
#define lc (x<<1)
#define rc (x<<1|1)
#define mid ((l+r)>>1)
#define lowbit(x) (x&(-x))
#define fan(x) (((x-1)^1)+1)
#define mp(x,y) make_pair(x,y)
#define clr(f,n) memset(f,0,sizeof(int)*(n))
#define cpy(f,g,n) memcpy(f,g,sizeof(int)*(n))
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

const int N=2e5+5,mod=998244353;
int n,a[N][5],dp1[N][3],dp2[N][3];
char s[5];

inline void _check(int x,int l,int r)
{
	assert(x>=l);
	assert(x<=r);	
}

inline int q_pow(int a,int b)
{
	int c=1;
	while(b)
	{
		if(b&1) c=a*1ll*c%mod;
		a=a*1ll*a%mod;b>>=1;
	}
	return c;
}

int win[3][3]={{0,0,2},{0,1,1},{2,1,2}};
int win2[3][3]={{1,1,0},{0,1,1},{1,0,1}};

signed main()
{
	freopen("rps.in","r",stdin);
	freopen("rps.out","w",stdout);
	n=read();
	_check(n,2,1000000);
	for(int i=1;i<=n;++i)
	{
		scanf("%s",s);
		int tmp=strlen(s);
		_check(tmp,3,3);
		for(int j=0;j<=2;++j)
		{
			a[i][j]=s[j]-'0';
			_check(a[i][j],0,1);
		}
	}
	for(int i=0;i<=2;++i)
		dp1[1][i]=a[1][i];
	for(int i=2;i<=n;++i)
		for(int j=0;j<=2;++j)
			if(a[i][j])
				for(int k=0;k<=2;++k)
					dp1[i][win[k][j]]=(dp1[i][win[k][j]]+dp1[i-1][k])%mod; 
	dp2[n+1][0]=dp2[n+1][1]=dp2[n+1][2]=1;
	for(int i=n;i>=1;--i)
		for(int j=0;j<=2;++j)
			for(int k=0;k<=2;++k)
				if(a[i][k]&&win2[j][k])
					dp2[i][j]=(dp2[i][j]+dp2[i+1][j])%mod;
	int all=1;
	for(int i=1;i<=n;++i)
	{
		int tmp=0;
		for(int j=0;j<=2;++j)
			tmp+=a[i][j];
		all=all*1ll*tmp%mod;
	}
	all=q_pow(all,mod-2);
	for(int i=1;i<=n;++i)
	{
		if(i==1)
		{
			int res=0;
			for(int j=0;j<=2;++j)
				if(a[i][j])
					res=(res+dp2[2][j])%mod;
			write(res*1ll*all%mod);putchar(' ');
			continue;
		}
		int res=0;
		for(int j=0;j<=2;++j)
			for(int k1=0;k1<=2;++k1)
				if(a[i][j]&&!win2[k1][j])
					res=(res+dp1[i-1][k1]*1ll*dp2[i+1][j]%mod)%mod;
		write(res*1ll*all%mod);putchar(' ');
	}
	return 0;
}
