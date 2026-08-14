#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
signed main(){
	fil();
	int n=read();
	for(int i=2;i*i<=n;i++) {
		if(n%i==0){
			cout<<1<<endl;
			return 0;
		}
	}
	cout<<0<<endl;
	return 0;
}

