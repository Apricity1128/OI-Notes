#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("money.in","r",stdin);
	freopen("money.out","w",stdout);
}
//f(x)=
#define db double 
int climbmount(){
	db T=1000,dt=0.97;
	srand(rand());
	while(T>1e-8) {
		int x=rand()%
	}
}
int check(int x){ //兑换 x 个 X 需要多少元。 
		
}
int main(){
	//fil();
	int q=read();
	for(int i=1;i<=q;i++) {
		a=read(),b=read(),c=read(),d=read(),x=read();
		int L=0,R=n;
		while(L<=R) {
			int mid=L+R>>1ll;
			if(check(mid)<=x) {
				ans=mid;
				L=mid+1;
			}else{
				R=mid-1;
			}
		}
	}
	return 0;
}

