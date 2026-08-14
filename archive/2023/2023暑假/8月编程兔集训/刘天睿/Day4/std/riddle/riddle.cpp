#include<cstdio>
#include<algorithm>
#include<cstring>
#define LL long long
using namespace std;
const int N=4e6+5;int n,m,k,cnt,x,y,last,tim,top,color;
int first[N],dfn[N],low[N],sta[N],c[N];
bool vis[N];
struct edge{int to,next;}e[N*3];
void ins(int u,int v){e[++cnt]=(edge){v,first[u]};first[u]=cnt;}
int read()
{
    int x=0,f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
    while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
    return x*f;
}
void tarjan(int x)
{
    low[x]=dfn[x]=++tim;
    sta[++top]=x;vis[x]=true;
    for(int i=first[x];i;i=e[i].next)
    {
        int to=e[i].to;
        if(!dfn[to])tarjan(to),low[x]=min(low[x],low[to]=min(low[x],low[to]));
        else if(vis[to])low[x]=min(low[x],dfn[to]);
    }
    if(low[x]==dfn[x])
    {
        color++;
        while(sta[top]!=x)vis[sta[top]]=false,c[sta[top--]]=color;
        vis[x]=false;c[x]=color;top--;
    }
}
bool check()
{
    for(int i=1;i<=n;i++)
        if(c[i]==c[i+n]||c[i+2*n]==c[i+3*n])return false;
    return true;
}
int main()
{
	freopen("riddle.in","r",stdin);
	freopen("riddle.out","w",stdout);
    n=read();m=read();k=read();
    for(int i=1;i<=m;i++)
    {
        x=read();y=read();
        ins(x+n,y);ins(y+n,x);
    }
    for(int i=1;i<=k;i++)
    {
        x=read();last=0;
        for(int j=1;j<=x;j++)
        {
            y=read();
            ins(y,y+2*n);ins(y+3*n,y+n);
            if(last)
            {
                ins(last+2*n,y+2*n);
                ins(y+3*n,last+3*n);
                ins(last+2*n,y+n);
                ins(y,last+3*n);
            }
            last=y;
        }
    }
    for(int i=1;i<=4*n;i++)if(!dfn[i])tarjan(i);
    if(check())printf("TAK");
    else printf("NIE");
    return 0;
}
