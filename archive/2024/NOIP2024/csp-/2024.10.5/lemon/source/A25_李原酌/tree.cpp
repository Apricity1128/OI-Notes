#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
#include<cstdio>
#include<cstring>
#define int long long
using namespace std;
const int N=5e6+10;
void fi(){
    freopen("tree.in","r",stdin);
    freopen("tree.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}
struct edge{int v,w;};
vector<edge>emp,e[N];
bool cmp(edge a,edge b){
    return a.w<b.w;
}
int n,m;
namespace rt{
    int fa[N];
    struct rt_eg{int u,v,w;}eg[N];
    bool cmp(rt_eg a,rt_eg b){
        return a.w<b.w;
    }
    int Find(int x){
        if(fa[x]==x)return x;
        return fa[x]=Find(fa[x]);
    }
    int ans=0,cnt=0;
    void kru(){
        for(int i=1;i<=m;i++)fa[i]=i;
        sort(eg+1,eg+m+1,cmp);
        for(int i=1;i<=m&&cnt<n-1;i++){
            int u=eg[i].u,v=eg[i].v,w=eg[i].w;
            int x=Find(u),y=Find(v);
            if(x!=y){
                cnt++;
                ans+=w;
                fa[x]=y;
                // cout<<u<<" "<<v<<" "<<w<<endl;
            }
        }
    }
}
namespace solve1{
    bool vis[N];
    int ans=0;
    string da="";
    void dfs(int u){
        vis[u]=1;
        int k=e[u].size();
        edge *l=new edge[k+1];
        for(int i=0;i<k;i++){
            l[i]=e[u][i];
        }
        sort(l,l+k,cmp);
        for(int i=0;i<k;i++){
            int v=l[i].v;
            if(vis[v])continue;
            ans+=l[i].w;
            dfs(v);
        }
    }
    void findMST(){
        int ok=rt::ans;
        for(int i=1;i<=n;i++){
            for(int j=0;j<=n;j++)vis[j]=0;
            ans=0;
            dfs(i);
            if(ans==ok)da.push_back('1');
            else da.push_back('0');
        }
    }
}

signed main(){
    fi();
    int t;
    cin>>t;
    while(t--){
        solve1::da="";
        rt::cnt=0;
        rt::ans=0;
        cin>>n>>m;
        for(int i=0;i<=n;i++){
            e[i]=emp;
        }
        for(int i=1;i<=m;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back((edge){v,i});
            e[v].push_back((edge){u,i});
            rt::eg[i]=(rt::rt_eg){u,v,i};
        }
        if(n<=5000){
            rt::kru();
            solve1::findMST();
            cout<<solve1::da<<endl;
        }
        else{
            cout<<"fuck"<<endl;
        }
    }
}
