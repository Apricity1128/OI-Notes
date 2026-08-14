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

const int N=2e6+5;
int n,l,r,a[N],b[N],sm1[N],sm2[N];

signed main()
{
	freopen("group.in","r",stdin);
	freopen("group.out","w",stdout);
	n=read();l=read();r=read();
	for(int i=1;i<=n;++i)
		a[i]=read();
	sort(a+1,a+1+n);
	reverse(a+1,a+1+n);
	int ans=-1;
	if((l&1)==0) ++l;
	if((r&1)==0) --r;
	int L=(l>>1)+1,R=(r>>1)+1,now=0;
	for(int i=1;i<=n;++i)
	{
		if(i<L) sm1[i]=a[i];
		else sm1[i]=sm1[i-L]+a[i];
		if(i<R) sm2[i]=a[i];
		else sm2[i]=sm2[i-R]+a[i];
	}
	for(int i=1;i<=n;++i)
		if(i*l<=n&&i*r>=n&&!((n-i)&1))
		{
			int lst=n-(n-i)/2;
			while(now+1<=i&&(now+1)*L+(i-now-1)*R>=lst) ++now;
			int tmp=sm1[now*L]+sm2[lst];
			if(lst-(i-now)*R>=0) tmp-=sm2[lst-(i-now)*R];
			ans=max(ans,tmp/i);
		}
	write(ans);
	return 0; 
}

