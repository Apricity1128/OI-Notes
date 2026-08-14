#include <bits/stdc++.h>
#define int long long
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
int work(int n) {
	if(n==0) return 0;
	if(n%2==0) return work(n/2);
	else {
		if(n%4==3) {
			return work(n/2+1)+1;
		}else{
			return work(n/2)+1;
		}
	}
}
signed main(){
//	fil();
	int T=read();
	while(T--) {
		int n=read();
		cout<<(int)work(n)<<"\n";
	}
	return 0;
}

