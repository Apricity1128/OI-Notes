#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("enchant.in","r",stdin);
	freopen("enchant.out","w",stdout);
}
int n;
const int N=1e5+10;
int a[N];
void work1(){
	if(n==1) {
		cout<<0;
		return ;
	}
	if(n==2) {
		cout<<(1+min(a[1],a[2]));
		return ;
	}
	if(n==3) {
		sort(a+1,a+1+n);
		cout<<min(a[1]+a[1]+a[2]+2,a[1]+a[2]+3);
	}
}
int main(){
//	fil();	
	n=read();
	int sum=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();sum+=a[i];
	}
	if(n<=3) {
		work1();
	}else if(sum==0){
		cout<<n-1<<endl;
	}else{
		cout<<"Too expensive!";
		return 0;
	}
	return 0;
}

