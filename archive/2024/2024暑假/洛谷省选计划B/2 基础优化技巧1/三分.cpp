#include <bits/stdc++.h>
#define ll long long
#define db if(0)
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
#define db double
int n;
const int N=1e4+5;
db a[N],b[N],c[N];
db calc(db x) {
	db res=-1e9;
	for(int i=1;i<=n;i++) {
		res=max(res,a[i]*x*x+b[i]*x+c[i]);
	}
	return res;
} 
void work(){
	n=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=read(),c[i]=read();
	db L=0,R=1000,_2=2;
	while(L<R) {
		db mid=(L+R)/_2;
		db eps=1e-10;
		if(calc(mid-eps)>calc(mid+eps)) {
			L=mid+eps;
		}else{
			R=mid-eps;
		}
	}
//	cout<<(L+R)/2.0<<endl;
	db p=calc(L);
	printf("%.4lf\n",p);
}
int main(){
	//fil();
	int T=read();
	while(T--) {
		work();
	}
	
	return 0;
}

