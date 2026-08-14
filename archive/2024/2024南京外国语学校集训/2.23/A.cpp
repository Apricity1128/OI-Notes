#include <bits/stdc++.h>
#define ll long long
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
int a[100];
void work() {
	int n=read(),sum=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();
//		if(a[i]==1) sum++;
	}
	int st=0;
	for(int i=1;i<=n;i++) {
		if(a[i]==1) {
			st=i;break;
		}
	}
	for(int i=n;i>=1;i--) {
		if(a[i]==1) {
			for(int j=i-1;j>=st;j--) {
				if(a[j]==0) {
					a[j]=1;sum++;break;
				}
			}
		}
	}
	cout<<sum<<endl;
}
int main(){
	//fil();
	int t=read();
	while(t--) work();
	return 0;
}

