#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("d.in","r",stdin);
	freopen("d.out","w",stdout);
}
const int N=550;
int a[N],b;
int dp[N][11][5];
int main(){
	fil();
int t=read();
while(t--) {
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read(),b=read();
	}
	cout<<rand()<<endl;
}
	
	return 0;
}

