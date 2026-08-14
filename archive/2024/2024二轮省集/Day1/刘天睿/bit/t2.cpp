#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("number.in","r",stdin);
	freopen("number.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void work() {
	int x=read(),y=read();
	if(x<y) {
		int k=y/x,p=y%x;
		if(p==0) {
			cout<<x<<endl;return ;
		}
		int B=1e5;
		if(p<B) {
			for(int i=1;i*i<=p;i++) {
				if(p%i==0) {
					if(i!=1)
					if(k%(i-1)==0) {
						int k2=k/(i-1);
						int n=x*k2+(p/i);
						if(n%x!=y%n) {
//							puts("NO");
						} 
						printf("%lld\n",n);						return ;
					}
					int ii=i;
					i=p/i;
					if(i!=1)
					if(k%(i-1)==0) {
						int k2=k/(i-1);
						int n=x*k2+(p/i);
						if(n%x!=y%n) {
//							puts("NO");
						} 
						printf("%lld\n",n);
//						printf("%lld\n",x*k2+(p/i));
								return ;
					}
					i=ii;
				}
			}
		}
		else{
			for(int i=1;i*i<=k;i++) {
				if(k%i==0) {
					int k1=i;
					if(p%(k1+1)==0) {
						int t=p/(k1+1);
						if(t<x) {
						int k2=k/i;
						int n=x*k2+t;
						if(n%x!=y%n) {
//							puts("NO");
						} 
						printf("%lld\n",n);
						return ;	
						}
						
					}
					k1=k/i;
					if(p%(k1+1)==0) {
						int t=p/(k1+1);
						if(t<x) {
						int k2=i;
						int n=x*k2+t;
						if(n%x!=y%n) {
//							puts("NO");
						} 
						printf("%lld\n",n);
						return ;	
						}
						
					}
				}
			}
		}
	}else if(x==y) {
		printf("%lld\n",x);
	}else {
		if((x+y)%x!=y%(x+y)) {
//			puts("NO");
		}
		printf("%lld\n",x+y);
	}
}
signed main() {
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}

