#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e5+100;
ll read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
int c[35][35];
int main(){
	freopen("island.in","r",stdin);
	freopen("island.out","w",stdout);
	int T;
	cin>>T;
	
//	while(1);
	for(int i=0;i<=32;i=i*2+1) {
		c[0][i]=0;	
	}
	for(int i=0;i<=32;i=i*2+2) c[0][i]=0;
	
while(T--){
	ll a,b;
	a=read(),b=read();
	if(a+b<=70)
	
	for(int i=0;i<70;i++){
		
	}
	cout<<rand();
}
	return 0;
}

