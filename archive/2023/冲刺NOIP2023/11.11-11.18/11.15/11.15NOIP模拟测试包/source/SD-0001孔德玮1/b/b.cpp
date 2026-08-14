#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<algorithm>
#define endl "\n"
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;

ll n,m,x,y;
int phi(int m){
    int res=m;
    int t=m;
    for(int i=2;i*i<=t;i++){
        if(m%i!=0)continue;
        while(m%i==0)m/=i;
        res=res/i*(i-1);
    }
    if(m!=1)res=res/m*(m-1);
    return res;
}
int P;
struct Mat{
    static const int S=2;
    ll a[S][S];
    Mat operator*(const Mat& b){
        Mat c{0,0,0,0};
        for(int i=0;i<S;i++)
            for(int j=0;j<S;j++)
                for(int k=0;k<S;k++)
                    c.a[i][j]=(c.a[i][j]+a[i][k]*b.a[k][j])%P;
        return c;
    }
};
Mat fpow(Mat a,ll b){
    if(b==1)return a;
    if(b&1)return a*fpow(a*a,b/2);
    else return fpow(a*a,b/2);
}

ll fpow(ll a,ll b){
    if(b==0)return 1;
    if(b&1)return a*fpow(a*a%m,b/2)%m;
    else return fpow(a*a%m,b/2);
}
signed main(){
	freopen("b.in","r",stdin);
	freopen("b.out","w",stdout);
    cin>>x>>y>>n>>m;
    P=phi(m);
    Mat mt{1,0,0,0};
    Mat trans{1,1,1,0};
    if(n==1){
        cout<<x<<endl;
        return 0;
    }
    else if(n==2){	
        cout<<y<<endl;
        return 0;
    }
    trans=fpow(trans,n-2);
    Mat nm=mt*trans;
    if(nm.a[0][0]==0)nm.a[0][0]+=P;
    if(nm.a[0][1]==0)nm.a[0][1]+=P;
    cout<<fpow(y,nm.a[0][0])*fpow(x,nm.a[0][1])%m<<endl;
    return 0;
}
