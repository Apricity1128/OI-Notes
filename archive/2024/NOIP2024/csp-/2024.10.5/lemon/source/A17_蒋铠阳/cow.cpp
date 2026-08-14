#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define F(i,x,y) for(int i=(x);i<=(y);++i)
#define Fo(i,x,y) for(int i=(x);i>=(y);--i)
const int N=2e5+10,mod=1e9+7;
int q,a[N];
#define fin(a) freopen(#a".in","r",stdin)
#define fout(a) freopen(#a".out","w",stdout)
signed main(){
    fin(cow);
    fout(cow);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>q;
    int x,y;
    ll ans=0,sum=0;
    while(q--){
        cin>>x>>y;
        a[x]=y;
        sum=0;
        ans=0;
        for(int i=1;i<=5000;++i){
            sum+=a[i];
            if(sum>0){
                sum--;
                (ans+=i)%=mod;
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}