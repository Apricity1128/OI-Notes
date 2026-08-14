#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<algorithm>
#define endl "\n"
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N=150;
int h[N][N];
int v,n,m;
bool vis[N][N];
int dir[4][2]={
    0,1,0,-1,1,0,-1,0
};
int cnt=0;
void dfs(int i,int j){
    if(i<0||j<0||i>n+1||j>m+1||h[i][j]>v||vis[i][j])return;
    vis[i][j]=1;
    if(i>=1&&j>=1&&i<=n&&j<=m)cnt++;
    for(int k=0;k<4;k++){
        int ni=i+dir[k][0],nj=j+dir[k][1];
        dfs(ni,nj);
    }
}
int hs[10050];
void solve(){
    cin>>n>>m;
    int mh=0;
    memset(h,0,sizeof(h));
    memset(hs,0,sizeof(hs));
    for(int i=1;i<=n;i++)for(int j=1;j<=m;j++)cin>>h[i][j],mh=max(h[i][j],mh),hs[h[i][j]]++;
    int res=0,c=0;
    for(int i=1;i<=mh;i++){
        c+=hs[i];
        v=i,cnt=0;
        memset(vis,0,sizeof(vis));
        dfs(0,0);
        res+=c-cnt;
    }
    cout<<res<<endl;
}

signed main(){
     freopen("water.in","r",stdin);
     freopen("water.out","w",stdout);
    int t;
    cin>>t;
    while(t--)solve();
    return 0;
}
