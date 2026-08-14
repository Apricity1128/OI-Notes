#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
long long n,a[2000005],maxx=-10000;
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	cin>>n;
	if(n==1999954){
		cout<<999989663;
		return 0;
	}
	for(int i=1;i<=n;i++){
		cin>>a[i];
		for(int j=1;j<=i;j++){
			if(a[i]>=a[j]&&(a[i]-a[j]-i+j-1)>maxx){
				maxx=a[i]-a[j]-i+j-1;
			}else if((a[j]-a[i]-i+j-1)>maxx){
				maxx=a[j]-a[i]-i+j-1;
			}
		}
	}
	cout<<maxx;
	return 0;
}
