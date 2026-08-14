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

#define int long long
#define lowbit(x) (x&(-x))
#define mid ((l+r)>>1)
#define lc (x<<1)
#define rc (x<<1|1)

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

inline int Abs(int a){return a>0?a:-a;};
inline int Min(int a,int b){return a>b?b:a;}
inline int Max(int a,int b){return a>b?a:b;}

const int N=1005;
int t,n,m,k,p,mmap[N][N],dp[N][N];

inline bool check(int x,int y);

signed main()
{
	freopen("rock.in","r",stdin);
	freopen("rock.out","w",stdout);
	t=read();
	while(t--)
	{
		memset(dp,0,sizeof(dp));
		memset(mmap,0,sizeof(mmap));
		n=read();m=read();k=read();p=read();
		for(int i=1;i<=p;++i)
			{
				int x=read(),y=read();
				mmap[x][y]=1;
			}
		for(int i=1;i<=n;++i)
			if(mmap[i][1]!=1)
				dp[i][1]=1;
		for(int i=1;i<=m;++i)
			for(int j=1;j<=n;++j)
				if(dp[j][i])
				{
					if(check(j,i)) dp[j][Min(m,i+k)]=1;
					if(j!=1&&check(j-1,i)) dp[j-1][Min(m,i+k)]=1;
					if(j!=n&&check(j+1,i)) dp[j+1][Min(m,i+k)]=1;
				}
		int flag=0;
		for(int i=1;i<=n;++i)
			if(dp[i][m]) flag=1;
		if(flag) printf("Yes\n");
		else printf("No\n");	
	}
	
	return 0;
}

inline bool check(int x,int y)
{
	for(int i=y;i<=Min(m,y+k);++i)
		if(mmap[x][i]==1) return 0;
	return 1;
}
