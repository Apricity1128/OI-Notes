#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
long long n,m,A,a[5000005],s,maxx=-1,ma,minn=10000001,mi;
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	cin>>n>>m>>A;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		if(a[i]>=maxx){
			ma=i;
			maxx=a[i];
		}
		if(a[i]<minn){
			mi=i;
			minn=a[i];
		}
	}
	if(A>=maxx){
		for(int i=m+1;i<=n;i++){
			s+=a[i];
		}
		cout<<2*A+s;
	}else{
		for(int i=1;i<=n-m;i++){
			s+=a[i];
		}
		cout<<2*maxx+s;
	}
	return 0;
}
