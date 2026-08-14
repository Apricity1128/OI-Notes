#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
int a[500010];
int main(){
	freopen("medium.in","r",stdin);
	freopen("medium.out","w",stdout);
	int T,n,k;
	cin>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		if(k==1){
			sort(a+1,a+1+n);
			cout<<a[(n+1)/2]<<"\n";
		}
	}
	return 0;
}
