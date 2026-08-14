#include<cstdio>
#include<iostream>
#define ll long long
using namespace std;
const int N=3e5+100;
int n;
ll a[N],b[N],minn=1e15,op,sum=1,ans;
int main(){
//	freopen("doge.in","r",stdin);
//	freopen("doge.out","w",stdout);
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i]>>b[i];
		if(b[i]<minn) minn=b[i],op=i;
	}
	op=op%n+1;
	while(sum<=n){
		a[op]=max((long long)0,a[op]);
		ans+=a[op];
		a[op%n+1]-=b[op];
		op=op%n+1;
		sum++;
	}
	cout<<ans<<endl;
	return 0;
} 
