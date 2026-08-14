#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define F(i,x,y) for(int i=(x);i<=(y);++i)
#define Fo(i,x,y) for(int i=(x);i>=(y);--i)
const int N=2e5+10;
int n,m;
struct node{
    int v,next,w;
}e[N<<1];
int head[N],tot;
void add(int u,int v,int w){
    e[++tot]={v,head[u],w};
    head[u]=tot;
}
struct Node{
    int u,v,w;
}ed[N];
int fa[N],vis[N];
vector<pair<int,int> > v,s;
#define fi first
#define se second
bool chk(){
    sort(s.begin(),s.end());
    for(int i=0,l=v.size();i<l;++i){
        if(v[i].fi==s[i].fi&&v[i].se==s[i].se) continue;
        if(v[i].se==s[i].fi&&v[i].fi==s[i].se) continue;
        return false;
    }return true;
}
int find(int x){
    if(fa[x]==x) return x;
    return fa[x]=find(fa[x]);
}
void dfs(int u){
    vis[u]=1;
    for(int i=head[u];i;i=e[i].next){
        int v=e[i].v;
        if(!vis[v]){
            s.push_back(make_pair(u,v));
            dfs(v);
        }
    }
}
void findMST(int x){
    memset(vis,0,sizeof(vis));
    s.clear();
    dfs(x);
}
void krus(){
    int tot=0;
    for(int i=1;i<=m;++i){
        int fx=find(ed[i].u);
        int fy=find(ed[i].v);
        if(fx!=fy){
            fa[fx]=fy;
            v.push_back(make_pair(fx,fy));
            tot++;
        }        
        if(tot==n-1) break;
    }
    sort(v.begin(),v.end());
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;++i) fa[i]=i;
    for(int i=1,x,y;i<=m;++i){
        cin>>x>>y;
        add(x,y,i);
        add(y,x,i);
        ed[i].u=x;
        ed[i].v=y;
        ed[i].w=i;
    }
    krus();
    for(int i=1;i<=n;++i){
        findMST(i);
        if(chk()) cout<<1;
        else cout<<0;
    }
    cout<<endl;
}
signed main(){
    fin(tree);
    fout(tree);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}