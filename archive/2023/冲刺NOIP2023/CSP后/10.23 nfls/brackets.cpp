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
	freopen("brackets.in","r",stdin);
	freopen("brackets.out","w",stdout);
}
const int N=1e7+100;
int c[N];
int main(){
	//fil();
	n=read(),x=read(),y=read(),z=read(),m0=read(),m1=read(),c[1]=read(),c[2]=read();
	for(int i=3;i<=n;i++) {
		int m;
		if(i%2==1) {
			m=m0;
		}else m=m1;
		c[i]=(c[i-1]*x+c[i-2]*y+z)%m+1;
	}
	for(int i=1;i<=n;i++) {
		if(i%2==1) {
			s.push(c[i]);
		}else{
			if(s.top()>=c[i]) {
				int x=s.top();s.pop();
				x-=c[i];
				s.push(x);
				f[i]=x
			}
		}
	}
	return 0;
}

