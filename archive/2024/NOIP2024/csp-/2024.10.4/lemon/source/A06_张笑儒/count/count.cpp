#include<bits/stdc++.h>
using namespace std;
const int mod=1e9+7;
struct node{
	long long x,y;
}a[20005];
map<pair<int,int>,bool> ma;
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	int T;
	cin>>T;
	while(T--){
		long long n,m,t,k;
		cin>>n>>m>>k>>t;
		a[0].y=-1;
		for(int i=1;i<=t;i++){
			cin>>a[i].x>>a[i].y;
			ma[make_pair(a[i].x,a[i].y)]=1;
		}
		if(t==0&&k==2){
			long long sum=0;
			sum=(sum+(n-1)*(n*m-4))%mod;
			sum=(sum+(m-1)*(n*m-4))%mod;
			sum=(sum+n*m-3)%mod;
			sum=(sum+(n-1)*(m-1)*(n*m-5))%mod;
			cout<<sum<<"\n";
			continue;
		} 
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}

