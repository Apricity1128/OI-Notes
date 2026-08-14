#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<algorithm>
#define endl "\n"
typedef long long ll;
using namespace std;
typedef pair<int,int> pii;
ll m,p,a,b;
int phi(int m){
    int res=m;
    int t=m;
    for(int i=2;i*i<=t;i++){
        if(m%i!=0)continue;
        while(m%i==0)m/=i;
        res=res/i*(i-1);
    }
    if(m!=1)res*=m-1;
    return res;
}
ll fpow(ll a,ll b,ll p){
    if(b==0)return 1;
    if(b&1)return a*fpow(a*a%p,b/2,p)%p;
    else return fpow(a*a%p,b/2,p);
}
bool chk(){
    ll r1=fpow(a,b,m);
    ll p=phi(m);
    ll r2=fpow(a,b%p+p,m);
    if(r1!=r2){
    	cout<<"!";
	}
    return r1==r2;
}

signed main(){
    
    m=rand();
    a=rand()*rand(),b=rand()*rand();
    while(chk()){
        cout<<"Pass"<<endl;
        m=rand();
        a=rand()*rand(),b=rand()*rand();
    }
    cout<<"Found"<<endl;
    cout<<m<<" "<<phi(m)<<" "<<a<<" "<<b<<endl;
    return 0;
}
