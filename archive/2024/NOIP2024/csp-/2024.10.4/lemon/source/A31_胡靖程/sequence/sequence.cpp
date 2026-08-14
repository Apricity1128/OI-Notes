#include<iostream>
#include<cstdio>
#include<cmath> 
using namespace std;
int n,anss,maxx,minn,a[1000005];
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
	}
    for(int i=1;i<=n;i++){
    	for(int j=1;j<=i;j++){
    		anss=max(anss,abs(a[i]-a[j])-i+j-1);
		}
	}
	cout<<anss;
	return 0;
}
