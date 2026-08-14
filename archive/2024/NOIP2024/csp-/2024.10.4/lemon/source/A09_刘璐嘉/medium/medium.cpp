#include<bits/stdc++.h>
using namespace std;
int n,k,a[500005];
int main(){
	freopen("medium.in","r",stdin);
	freopen("medium.out","w",stdout);
	cin>>n>>k;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	sort(a+1,a+1+n);
	cout<<a[(n+1)/2]<<"\n";
	return 0;
}
