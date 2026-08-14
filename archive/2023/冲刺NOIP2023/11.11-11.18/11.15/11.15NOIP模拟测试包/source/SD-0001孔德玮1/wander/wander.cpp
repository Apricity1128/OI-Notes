#include<iostream>
#include<iomanip>
#include<cstdio>
#include<vector>
#include<cstring>
#include<algorithm>
#define endl "\n"
using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int,int> pii;
int n,m;
const int N=550;
vector<int> G[N];
ld mt[N][N];
ld d[N],x[N],es[N*N];
signed main(){
    freopen("wander.in","r",stdin);
    freopen("wander.out","w",stdout);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
        d[u]++,d[v]++;
    }
    for(int i=1;i<=n;i++)d[i]=1/d[i];
    for(int i=1;i<n;i++){
        mt[i][i]=1;
        for(int j:G[i]){
            if(j==n)continue;
            mt[i][j]=-d[j];
        }
    }
    mt[1][n]=1;
    for(int i=1;i<=n-1;i++){
        int k=i;
        for(int j=1;j<=n-1;j++){
            if(k==j)continue;
            ld v=mt[j][i]/mt[k][i];
            for(int l=1;l<=n;l++)mt[j][l]-=mt[k][l]*v;
        }
    }
    for(int i=1;i<n;i++){
        x[i]=mt[i][n]/mt[i][i];
    }
    int ec=0;
    for(int i=1;i<=n;i++){
        for(int j:G[i]){
            if(j>i)continue;
            es[++ec]=x[i]*d[i]+x[j]*d[j];
        }
    }
    sort(es+1,es+1+ec,greater<ld>());
    ld res=0;
    for(int i=1;i<=m;i++){
        res+=i*es[i];
    }
    cout<<fixed<<setprecision(3)<<res<<endl;
    return 0;
}
