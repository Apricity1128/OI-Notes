#include<bits/stdc++.h>
using namespace std;
#define is ==
int main(){
	freopen("b.in","r",stdin);
	freopen("b.out","w",stdout);
	int x,y,n,m;cin>>x>>y>>n>>m;
	if(n is 1){cout<<x%m<<endl;return 0;}
	if(n is 2){cout<<y%m<<endl;return 0;}
	int l1,l2=x,now=y;
	for(int i=1;i<=n-2;i++){
		l1=l2,l2=now;
		now=(l1*l2)%m;
	}
	cout<<now<<endl;
	return 0;
} 
