#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int a[1000],sum[1000];
int main() {
//	fil();
int t=read();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read(); 
	}
	int cnt=0;
	for(int i=0;i<(1<<n);i++) {
		int tag=1,t=511;
		for(int j=1;j<=n;j++) {
			int sum=511;
			if(i&(1<<(j-1)))  {	
				t&=a[j];
				for(int k=1;k<=n;k++) {
					if(k==j) continue;
					if(i&(1<<(k-1))) {
						sum&=a[k];
					}
				}
				if(sum==0) tag=0;
			}
		}
		
		if(tag==1&&t==0) {
			int res=511;	
			for(int j=1;j<=n;j++) if(i&(1<<(j-1))) {
				cout<<j<<" ";
			}
			cout<<endl;
			cnt++;
		} 
	}
	for(int i=1;i<=n;i++) cout<<sum[i]<<endl;
	cout<<cnt<<endl;
	return 0;
}

