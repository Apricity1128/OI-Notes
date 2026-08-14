#include<iostream>
#include<cstdio>
using namespace std;
const int N=5000;
typedef long long ll;
ll f[N][N];
ll a[N],n,m;
int main(){
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i],a[i+n]=a[i];
    m=n*2;
    for(int i=1;i<=n;i++)f[i][i]=((n)%2)*a[i];
    for(int len=1;len<=n;len++){
        for(int l=1,r=len;r<=m;l++,r++){
            int s=(r-l+n)%2;
            if(s==0){
                f[l][r]=a[l]>a[r]?f[l+1][r]:f[l][r-1];
            }else{
                f[l][r]=max(f[l+1][r]+a[l],f[l][r-1]+a[r]);
            }
        }
    }
    ll ans=0;
    for(int i=1;i<=n;i++){
        ans=max(ans,a[i]+f[i+1][i+n-1]);
    }
    cout<<ans<<endl;
}
