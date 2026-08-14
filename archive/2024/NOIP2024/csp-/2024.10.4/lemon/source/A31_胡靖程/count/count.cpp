#include<iostream>
#include<cstdio>
using namespace std;
const int INF=1e9+7;
int T,n,m,k,t;
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	cin>>T;
	while(T--){
		cin>>n>>m>>k>>t;
		long long ans=0,cnt=n*m-2;
		for(int i=1;i<n;i++){
			for(int j=1;j<=m;j++){
				if(j!=m&&cnt>0){
					cnt--;
				}
				ans+=cnt;
				ans%=INF;
			}
			if(cnt>0){
				cnt--;
			}
		}
		for(int i=1;i<=m-2;i++){
			ans+=i;
			ans%=INF;
		}
		cout<<ans%INF<<endl;
	}
	return 0;
}
