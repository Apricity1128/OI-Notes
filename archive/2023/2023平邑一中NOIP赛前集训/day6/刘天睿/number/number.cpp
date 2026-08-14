#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("number.in","r",stdin);
	freopen("number.out","w",stdout);
}
int h(int x){
	int sum=0;
	while(x) {
		sum+=x%10;x/=10; 
	}
	return sum;
}
int m;
int f(int x){
	return (x+(h(x)+9)%10+1)%m;
}
signed main(){
	fil();
	int T=read();
	while(T--) {
		int s=read(),n=read();
		m=read();
		for(int i=1;i<=n;i++) {
			s=f(s);
		}
		cout<<s<<endl;
	}
	return 0;
}

