#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("qiang.in","r",stdin);
	freopen("qiang.out","w",stdout);
}
int k,n;
bool check(int x){
	while(x) {
		if(x%10==9) return 0;
		x/=10;
	}
	return 1;
}
signed main(){
	fil();
	k=read(),n=read();
	int t=pow(10,k);
	int cnt=0;
	for(int i=1;i<=(1e7);i++) {
		int x=i*(t-1);
		if(check(x)) {
			++cnt;
			if(cnt==n) return printf("%lld\n",i),0;
//			cout<<++cnt<<" "<<i<<endl;
		}
	}
	return 0;
}

