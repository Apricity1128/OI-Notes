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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int a[1000];
void insert(int x) {
	for(int i=52;i>=0;i--) {
		if(x>>i&1) {
			if(!a[i]) {	a[i]=x;break;	}
			else x^=a[i];
		}
	}
} 
int querymax() {
	int ans=0;
	for(int i=52;i>=0;i--) {
		ans=max(ans,ans^a[i]);
	}
	return ans;
} 
signed main(){
	//fil();
	int n=read();for(int i=1;i<=n;i++) insert(read());
	cout<<querymax();
	return 0;
}

