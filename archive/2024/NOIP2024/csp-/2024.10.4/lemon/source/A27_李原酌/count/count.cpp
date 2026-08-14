#include<iostream>
#include<cstdio>
#include<queue>
#define int long long
using namespace std;
void fi(char *in="test.in",char *out="test.out"){freopen(in,"r",stdin);freopen(out,"w",stdout);ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
const int MD=1e9+7,MD1d2=500000004;

signed main(){
	fi("count.in","count.out");
	int T;
	cin>>T;
	while(T--){
		int n,m,k,t;
		cin>>n>>m>>k>>t;
		if(k==3){
			cout<<"fuck"<<endl;
			while(t--){
				int x,y;
				cin>>x>>y;
			}
			continue;
		}
		int num=n*m%MD;
		int ans=(num*(num-5+MD)%MD+2*n+2*m+MD)%MD;
		cout<<ans*MD1d2%MD<<endl;
	}
}
