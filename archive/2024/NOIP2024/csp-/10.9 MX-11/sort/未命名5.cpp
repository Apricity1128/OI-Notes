#include<bits/stdc++.h>
#define fs first
#define sc second
#define int long long
using namespace std;
inline int read(){
    char ch=getchar();int x=0;bool f=1;
    while(ch<'0'||'9'<ch){if(ch=='-')f=0;ch=getchar();}
    while('0'<=ch&&ch<='9'){x=(x<<1)+(x<<3)+ch-'0';ch=getchar();}
    return f?x:-x;
}
const int N=153;
struct edge{
    int nxt,v;
}ed[N<<1];
int en,first[N];
void add(int u,int v){
    ed[++en]={first[u],v};
    first[u]=en;
}
int n,a[N],siz[N][N],f[N][N][N][2][2];
void init(int u,int fa){
    siz[u][u]=1;
    for(int i=first[u];i;i=ed[i].nxt)
        if(ed[i].v!=fa)
            init(ed[i].v,u),siz[u][ed[i].v]=siz[ed[i].v][ed[i].v],siz[u][u]+=siz[ed[i].v][ed[i].v];
    siz[u][fa]=n+1-siz[u][u];
}
struct node{
    int x,y,fx,fy,sum;
    bool operator <(const node &a)const{
        if(a.x>x)return 1;
        else if(a.y>y)return 1;
        else return 0;
    }
};
vector<pair<int,node>>q;
void dfs(int x,int fx,int y,int fy,int len,int sum){
    if(len>1)q.push_back({len,{x,y,fx,fy,sum}});
    if(len==2)f[x][y][0][0][0]=0;
    for(int i=first[x];i;i=ed[i].nxt)
        if(ed[i].v!=fx)
            dfs(ed[i].v,x,y,fy,len+1,sum+n-siz[x][fx]-siz[x][ed[i].v]+(len>1));
}
void bfs(){
    for(auto IT:q){
        node it=IT.sc;
        int x=it.x,y=it.y,fx=it.fx,fy=it.fy,sum=it.sum;
        for(int k=0;k<n&&k<sum;k++)//拓展冗余边，可以无限消除，所以 k 从小到大转移，类似于完全背包
            f[x][y][k+1][0][0]=max(f[x][y][k+1][0][0],f[x][y][k][0][0]);
        for(int k=0;k<n;k++)
            f[x][y][k+1][1][0]=max(f[x][y][k+1][1][0],f[x][y][k][0][0]+a[k+1]),//[封口
            f[x][y][k+1][0][1]=max(f[x][y][k+1][0][1],f[x][y][k][0][0]+a[k+1]);//]封口
        for(int k=0;k<n&&k<sum+n+1-siz[x][fx];k++)//处理冗余边
            f[x][y][k+1][1][0]=max(f[x][y][k+1][1][0],f[x][y][k][1][0]);
        for(int k=0;k<n&&k<sum+n+1-siz[y][fy];k++)//处理冗余边
            f[x][y][k+1][0][1]=max(f[x][y][k+1][0][1],f[x][y][k][0][1]);
        for(int k=0;k<n;k++)
            f[x][y][k+1][1][1]=max(f[x][y][k+1][1][1],f[x][y][k][1][0]+a[k+1]),//[]封口
            f[x][y][k+1][1][1]=max(f[x][y][k+1][1][1],f[x][y][k][0][1]+a[k+1]);
        for(int k=0;k<n&&k<sum+n+2-siz[x][fx]+n-siz[y][fy];k++)//处理冗余边
            f[x][y][k+1][1][1]=max(f[x][y][k+1][1][1],f[x][y][k][1][1]);
        for(int i=first[y];i;i=ed[i].nxt)
            if(ed[i].v!=fy)
                for(int k=0;k<n;k++)
                    f[x][ed[i].v][k+1][0][0]=max(f[x][ed[i].v][k+1][0][0],f[x][y][k][0][0]+a[k+1]),//()扩展
                    f[x][ed[i].v][k+1][1][0]=max(f[x][ed[i].v][k+1][1][0],f[x][y][k][1][0]+a[k+1]);//[)扩展
        for(int i=first[x];i;i=ed[i].nxt)
            if(ed[i].v!=fx)
                for(int k=0;k<n;k++)
                    f[ed[i].v][y][k+1][0][0]=max(f[ed[i].v][y][k+1][0][0],f[x][y][k][0][0]+a[k+1]),//()扩展
                    f[ed[i].v][y][k+1][0][1]=max(f[ed[i].v][y][k+1][0][1],f[x][y][k][0][1]+a[k+1]);//(]扩展
    }
}
void Main(){
    n=read();en=0;
    for(int i=1;i<=n+1;i++)first[i]=0;
    for(int i=1;i<=n;i++)a[i]=read();
    for(int i=1;i<=n;i++){
        int u=read(),v=read();
        add(u,v);add(v,u);
    }
    if(n==1)return printf("%lld\n",a[1]),void();
    init(1,0);
    for(int u=1;u<=n+1;u++)
        for(int i=first[u];i;i=ed[i].nxt)
            dfs(ed[i].v,u,u,ed[i].v,1,0);
    sort(q.begin(),q.end(),[](pair<int,node>a,pair<int,node>b){return a.fs<b.fs;});
    bfs();q.clear();
    int ans=0;
    for(int u=1;u<=n+1;u++)
        for(int v=1;v<=n+1;v++){
            if(u!=v)ans=max(ans,f[u][v][n][1][1]);
            siz[u][v]=0;
            for(int k=0;k<=n;k++)
                f[u][v][k][0][0]=f[u][v][k][0][1]=f[u][v][k][1][0]=f[u][v][k][1][1]=-0x3f3f3f3f3f3f3f3f;
        }
    printf("%lld\n",ans);
}
signed main(){
    // freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    memset(f,-0x3f,sizeof(f));
    int T=read();
    while(T--)Main();
    return 0;
}
