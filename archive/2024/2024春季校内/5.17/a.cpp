#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int ans[1000010],m;
void work() {
	int n=read();
	printf("%d\n",lower_bound(ans+1,ans+1+m,n)-ans);
}
int main(){
	//fil();
	for(int i=1;i<=100000;i++) {
		int t=i/3;
		int p=i%3;
		if(p==0) {
			ans[i]=6*t*t;
		}
		if(p==1) {
			ans[i]=6*t*t+t*2*2;
		}
		if(p==2) {
			ans[i]=6*t*t+t*2*2+2*(2*(t+1)-1);
		}
		m=i;
		if(ans[i]>1e9+10||ans[i]<0) break;
	}
	int T=read();while(T--) work();
	return 0;
}


