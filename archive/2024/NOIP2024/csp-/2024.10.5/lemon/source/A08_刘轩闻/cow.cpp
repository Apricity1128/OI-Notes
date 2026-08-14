#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
long long q,x,y,s,t[100000007],sum;
int main(){
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
	cin>>q;
	for(long long i=1;i<=q;i++){
		cin>>x>>y;
		x=x%1000000007;
		y=y%1000000007;
		t[x]=y;
		for(long long j=1;j<=x+y+1000007;j++){
			if(t[j]!=0){
				s+=t[j];
			}
			if(s){
				s--;
				sum+=j;
				sum=sum%1000000007; 
			}
		}
		cout<<sum<<endl;
		s=0;
		sum=0;
	}
	return 0;
}
