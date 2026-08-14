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

#define uch unsigned char 
#define fi first
#define se second
#define max(a,b) ((a)>(b)?(a):(b)) 
#define min(a,b) ((a)<(b)?(a):(b)) 
#define abs Abs
#define lc (x<<1)
#define rc (x<<1|1)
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

const int N=205;
int n,l,r,L,R,m;
int a[N],b[N],dp[N][N][N],sm[N][N][N];

inline bool check(int x)
{
	for(int i=0;i<=n;++i)
		for(int j=0;j<=n;++j)
			for(int k=0;k<=n;++k)
				dp[i][j][k]=-INF;
	dp[0][0][0]=0;
	for(int i=1;i<=n;++i)
		for(int j=0;j<=i;++j)
			for(int k=0;k<=i;++k)
			{
				if(j>=1) dp[i][j][k]=max(dp[i][j][k],dp[i-1][j-1][k]);
				if(k<=n-1) dp[i][j][k]=max(dp[i][j][k],dp[i-1][j][k+1]);
				if(l/2<=k)
				{
					for(int p=L;p<=R&&p<=k&&p<=n-j;++p)
						dp[i][j][k]=max(dp[i][j][k],dp[i-1][j+p][k-p]+(a[i]^b[p*2+1])-x);
				}
			}
	return dp[n][0][0]>=0;
}

signed main()
{
	freopen("groupp.in","r",stdin);
	freopen("groupp.out","w",stdout);
	n=read();l=read();r=read();
	L=l/2;R=(r-1)/2;
	m=(r-1)/2-l/2+1;l/=2;
	if(m==0)
	{
		puts("-1");
		return 0;
	}
	for(int i=1;i<=n;++i)
		a[i]=read();
	for(int i=1;i<=n;++i)
		b[i]=read();
	sort(a+1,a+1+n);
	int l=0,r=2e6,ps=-1;
	while(l<=r)
	{
		int mid=((l+r)>>1);
		if(check(mid))
			ps=mid,l=mid+1;
		else r=mid-1;
	}
	if(ps==-1)
	{
		puts("-1");
		return 0;
	}
	write(ps);
	return 0;
}
