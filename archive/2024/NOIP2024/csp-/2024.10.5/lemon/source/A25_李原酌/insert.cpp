#include<iostream>
#include<algorithm>
#include<cmath>
#include<cstdio>
#define int long long
#define ll long long
#define max(X,Y) ((X)>(Y)?(X):(Y))
#define cin std::cin
#define ios std::ios
#define cout std::cout
#define endl std::endl
const int N=5e6+10;
int st[N][30],a[N],cnt[N],f[N];
int n,m,A,ans;
void fi(){
    freopen("insert.in","r",stdin);
    freopen("insert.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

inline void init(){
    int H=log2(n);
    for(register int i=1;i<=n;i++)st[i][0]=a[i];
    for(register int j=1;j<=H;j++)
        for(register int i=1;i+(1<<j)-1<=n;i++)
            st[i][j]=max(st[i][j-1],st[i+(1<<j-1)][j-1]);
}
inline int ask(int x,int y){int H=log2(y-x+1);return max(st[x][H],st[y-(1<<H)+1][H]);}



signed main(){
    fi();
    cin>>n>>m>>A;
    for(int i=1;i<=n;i++)cin>>a[i];
    init();
    for(int i=1;i+m-1<=n;i++){
        int mx=ask(i,i+m-1);
        ans+=mx;
    }
    int maxa=max(ans+max(A,ask(1,m-1)),ans+max(A,ask(n-m+2,n)));
    
    for(int i=1;i<=m&&i+m-2<=n;i++){
        ans+=max(ask(i,i+m-2),A);
    }
    for(int i=1;i<m&&i+m-1<=n;i++){
        ans-=ask(i,i+m-1);
        // cout<<ans<<endl;
    }
    // cout<<ans<<endl;
    maxa=max(ans,maxa);
    for(int i=m;i<=n-m+1;i++){
        ans+=ask(i-m+1,i);
        ans-=max(ask(i-m+1,i-1),A);
        ans-=ask(i,i+m-1);
        ans+=max(ask(i+1,i+m-1),A);
        maxa=max(maxa,ans);
        // cout<<ans<<endl;
    }

    cout<<maxa<<endl;
}