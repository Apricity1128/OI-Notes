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
	freopen("kitty.in","r",stdin);
	freopen("kitty.out","w",stdout);
}
int exgcd(int a,int b,int &x,int &y){
	if(!b) {
		x=1,y=0;
		return a;
	}
	int tx,ty,d=exgcd(b,a%b,tx,ty);
	x=ty;
	y=tx-(a/b)*ty;
	return d;
}
int main(){
//	fil();
	int x=0,y=0;
	cout<<exgcd(7,10,x,y) <<endl;
	cout<<(x)%1000000<<endl<<y<<endl;	
	return 0;
}

