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
const int N=5e5+50;
int id[N],a[N],s[N],s1[N],s2[N],s3[N];
int calc(int x,int l,int r) {
	return s2[r]-s2[l-1]-s1[x-1]*(r-l+1);
}
signed main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	s[n]=a[n];
	for(int i=n-1;i>=1;i--) {
		s[i]=s[i+1]+(n-i+1)*a[i];
	}
	for(int i=1;i<=n;i++) {
		s1[i]=s1[i-1]+a[i];
	}
	for(int i=1;i<=n;i++) {
		s2[i]=s2[i-1]+s1[i];
	}
	for(int i=1;i<=n;i++) {
		s3[i]=s3[i-1]+calc(i,i,n);
	}
	id[1]=1;
	for(int i=2;i<=n;i++) {
		id[i]=id[i-1]+(n-i+2);
//		cout<<id[i]<<"\n";
	}
	int q=read();
	for(int i=1;i<=q;i++) {
		int l=read(),r=read();
		int x0=upper_bound(id+1,id+1+n,l)-id-1;
		int y0=x0+l-id[x0];
		
		int x1=upper_bound(id+1,id+1+n,r)-id-1;
		int y1=x1+r-id[x1];
		
//		cout<<x0<<" "<<y0<<" "<<x1<<" "<<y1<<endl;
//		assert(x0<=y0);
		if(x0==x1) {
			cout<<calc(x0,y0,y1)<<"\n";continue;
		}
		int t=s3[x1-1]-s3[x0]+calc(x0,y0,n)+calc(x1,x1,y1);
		cout<<t<<"\n";
	}
	return 0;
}

