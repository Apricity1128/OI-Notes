#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=5e5+5;
int a[N],b[N];
void work() {
	int n=read();
	for(int i=1;i<=n-1;i++) a[i]=read();
	for(int i=0;i<=n+1;i++) b[i]=0;
	for(int i=1;i<n;i++) {
		for(int j=0;j<30;j++) {
			if(a[i]&(1<<j)) {
				b[i]|=(1<<j);		
				b[i+1]|=(1<<j);
			}
		}
	}
	for(int i=1;i<n;i++) {
		if((b[i]&b[i+1])!=a[i]) return puts("-1"),void();
	}
	for(int i=1;i<=n;i++) {
		cout<<b[i]<<" ";
	}
	cout<<"\n";
}
int main() {
//	fil();
	int T=read(); 
	while(T--) work();
	
	return 0;
}

