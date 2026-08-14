#include<iostream>
#include<cstdio>
typedef long long ll;
using namespace std;
ll n,s,m,k;
const int N=100;
ll a[N],b[N];
int main(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
    cin>>n>>s>>m>>k;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
    if(s>m)swap(s,m);
    m--;
    int l=m-s+1;
    for(int i=1;i<=n;i++){
        if(i>=s&&i<=m){
            b[i]=a[s+((i-s+1)+k-1)%l+1-1];
        }else{
        	int j=i-(i>s?l:0);
            int id=(j+k-1)%(n-l)+1;
            if(id<s)b[i]=a[id];
            else b[i]=a[id+l];
        }
    }
    for(int i=1;i<=n;i++){
        cout<<b[i]<<" ";
    }
    return 0;
}
