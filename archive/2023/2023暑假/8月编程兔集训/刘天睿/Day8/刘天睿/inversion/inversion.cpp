#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
int n;
const int N=5e5+100;
struct BIT{
	#define lowbit(x) (x&-x)
	int t[N];
	void update(int x,int k){
		while(x<=n) {
			t[x]+=k;
			x+=lowbit(x);
		}
	}
	int query(int x){
		int sum=0;
		while(x) {
			sum+=t[x];
			x-=lowbit(x);
		}
		return sum;
	}
}t;
int a[N];
int main(){
	freopen("inversion_ex.in","r",stdin);
	freopen("inversion.out","w",stdout);
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int sum=0;
	int u=a[n-2],v=a[n-1],w=a[n];
	if(u<w&&w<v) {
		for(int j=1;j<=n-3;j++) {
			printf("%d ",a[j]);
		} 
		printf("%d %d %d",w,u,v);
	}else if(u<v&&w<u&&v>w){
		for(int j=1;j<=n-3;j++) {
			printf("%d ",a[j]);
		} 
		printf("%d %d %d",v,w,u);
	}else{
		for(int i=1;i<=n;i++) {
			sum+=n-(t.query(a[i]));
			t.update(a[i],1);
		}
		for(int i=1;i<=n;i++) t.update(a[i],-1);
//		return 0;
		for(int i=1;i<=n;i++){
			next_permutation(a+1,a+1+n);
			int s=0;
			for(int i=1;i<=n;i++) {
				s+=n-(t.query(a[i]));
				t.update(a[i],1);
			}		
			if(s==sum) {
				for(int j=1;j<=n;j++) {
					printf("%d ",a[j]);
				}
				return 0;
			}
			for(int i=1;i<=n;i++) {
				t.update(a[i],-1);
			}
				
		}
	}
	
	return 0;
}

