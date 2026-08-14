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

int T,n,m,a,b;

struct L
{
	int x,y,h,w;
};

vector<L> ans;

int vis[3][15],ok;
map<pair<int,int>,int> used;

void dfs()
{
	int s1=0,s2=0;
	for(int i=1;i<=m;++i)
	{
		s1|=(vis[1][i]<<(i-1));
		s2|=(vis[2][i]<<(i-1));
	}
	if(s1==(1<<m)-1&&s2==(1<<m)-1)
	{
		ok=1;
		return;
	}
	if(used.count(mp(s1,s2)))
		return;
	used[mp(s1,s2)]=1;
	for(int i=1;i<=n;++i)
		for(int j=1;j<=m;++j)
			if(!vis[i][j])
			{
				for(int I=1;i+I<=n;++I)
				{
					if(vis[i+I][j]) break;
					for(int J=1;j+J<=m;++J)
					{
						if(vis[i][j+J]) break;
						ans.push_back((L){i,j,I,J});
						vis[i][j]=1;
						for(int k=1;k<=I;++k) vis[i+k][j]=1;
						for(int k=1;k<=J;++k) vis[i][j+k]=1;
						dfs();if(ok) return;
						ans.pop_back();vis[i][j]=0;
						for(int k=1;k<=I;++k) vis[i+k][j]=0;
						for(int k=1;k<=J;++k) vis[i][j+k]=0;
					}
					for(int J=-1;j+J>=1;--J)
					{
						if(vis[i][j+J]) break;
						ans.push_back((L){i,j,I,J});
						vis[i][j]=1;
						for(int k=1;k<=I;++k) vis[i+k][j]=1;
						for(int k=-1;k>=J;--k) vis[i][j+k]=1;
						dfs();if(ok) return;
						ans.pop_back();vis[i][j]=0;
						for(int k=1;k<=I;++k) vis[i+k][j]=0;
						for(int k=-1;k>=J;--k) vis[i][j+k]=0;
					}
				}
				for(int I=-1;i+I>=1;--I)
				{
					if(vis[i+I][j]) break;
					for(int J=1;j+J<=m;++J)
					{
						if(vis[i][j+J]) break;
						ans.push_back((L){i,j,I,J});
						vis[i][j]=1;
						for(int k=-1;k>=I;--k) vis[i+k][j]=1;
						for(int k=1;k<=J;++k) vis[i][j+k]=1;
						dfs();if(ok) return;
						ans.pop_back();vis[i][j]=0;
						for(int k=-1;k>=I;--k) vis[i+k][j]=0;
						for(int k=1;k<=J;++k) vis[i][j+k]=0;
					}
					for(int J=-1;j+J>=1;--J)
					{
						if(vis[i][j+J]) break;
						ans.push_back((L){i,j,I,J});
						vis[i][j]=1;
						for(int k=-1;k>=I;--k) vis[i+k][j]=1;
						for(int k=-1;k>=J;--k) vis[i][j+k]=1;
						dfs();if(ok) return;
						ans.pop_back();vis[i][j]=0;
						for(int k=-1;k>=I;--k) vis[i+k][j]=0;
						for(int k=-1;k>=J;--k) vis[i][j+k]=0;
					}
				}
			}
}

signed main()
{
	freopen("cover.in","r",stdin);
	freopen("cover.out","w",stdout);
	T=read();
	while(T--)
	{
		n=read();m=read();
		a=read();b=read();
		ans.clear();int tg=0;
		if(n>m) swap(n,m),swap(a,b),tg=1;
		if(n==1)
		{
			if(m==1)
				puts("0");
			else puts("-1");
			continue;
		}
		int flg=1;
		if(n==2)
		{
			if(m<=7)
			{
				memset(vis,0,sizeof(vis));
				used.clear();
				vis[a][b]=1;ok=0;dfs();
				if(ok==0) flg=0;
			}
			else
			{
				int qwq=0;
				if(b-1>m-b) qwq=1,b=m-b+1;
				if(b==1)
				{
					ans.push_back((L){2,2,-1,-1});
					ans.push_back((L){2,3,-1,m-4});
					ans.push_back((L){1,m,1,4-m});
				}
				else if(b==2)
				{
					ans.push_back((L){2,1,-1,1});
					ans.push_back((L){2,3,-1,m-4});
					ans.push_back((L){1,m,1,4-m});
				}
				else
				{
					ans.push_back((L){1,1,1,b-2});
					ans.push_back((L){2,b+1,-1,-b+1});
					ans.push_back((L){1,b+2,1,m-b-3});
					ans.push_back((L){2,m,-1,-(m-b-3)});
				}
				for(int i=0;i<SZ(ans);++i)
				{
					if(a==2) ans[i].x=3-ans[i].x,ans[i].h*=-1;
					if(qwq) ans[i].y=m-ans[i].y+1,ans[i].w*=-1;
				}
			}
		}
		else
		{
			int u=a-1,d=n-a;
			int l=b-1,r=m-b;
			int lst=-1;
			while(d||u)
			{
				if(l&&u)
				{
					ans.push_back((L){u,l,(n-u-d),(m-l-r)});
					lst=0;l--;u--;
				}
				if(r&&u)
				{
					ans.push_back((L){u,m-r+1,(n-u-d),-(m-l-r)});
					lst=1;r--;u--;
				}
				if(l&&d)
				{
					ans.push_back((L){n-d+1,l,-(n-u-d),(m-l-r)});
					lst=2;l--;d--;
				}
				if(r&&d)
				{
					ans.push_back((L){n-d+1,m-r+1,-(n-u-d),-(m-l-r)});
					lst=3;r--;d--;
				}
			}
			int ps=SZ(ans)-1;
			if(l)
			{
				int tg2;
				if(lst==0) tg2=1,ans[ps].h--;
				if(lst==1) tg2=0,ans[ps].w++;
				if(lst==2) tg2=0,ans[ps].h++;
				if(lst==3) tg2=1,ans[ps].w++;
				while(l)
				{
					if(tg2==0)
					{
						ans.push_back((L){1,l,n-1,1});
						if(l!=1) ans[SZ(ans)-1].h--;
					}
					else
					{
						ans.push_back((L){n,l,-(n-1),1});
						if(l!=1) ans[SZ(ans)-1].h++;
					}
					tg2^=1;l--;
				}
			}
			if(r)
			{
				int tg2;
				if(lst==0) tg2=0,ans[ps].w--;
				if(lst==1) tg2=1,ans[ps].h--;
				if(lst==2) tg2=1,ans[ps].w--;
				if(lst==3) tg2=0,ans[ps].h++;
				while(r)
				{
					if(tg2==0)
					{
						ans.push_back((L){1,m-r+1,n-1,-1});
						if(r!=1) ans[SZ(ans)-1].h--;
					}
					else
					{
						ans.push_back((L){n,m-r+1,-(n-1),-1});
						if(r!=1) ans[SZ(ans)-1].h++;
					}
					tg2^=1;r--;
				}
			}
		}
		if(!flg)
		{
			puts("-1");
			continue;
		}
		write(SZ(ans));puts("");
		for(int i=0;i<SZ(ans);++i)
		{
			if(tg)
			{
				swap(ans[i].x,ans[i].y);
				swap(ans[i].h,ans[i].w);
			}
			write(ans[i].x);putchar(' ');
			write(ans[i].y);putchar(' ');
			write(ans[i].h);putchar(' ');
			write(ans[i].w);puts("");
		}
	}
	return 0;
}
