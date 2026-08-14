#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define db double
const db M=10000;
db Rand(){
	return (db)rand()/(RAND_MAX*1.0);
}
db a[100];

db l,r;
int n;
db calc(db x){
	db res=0,xx=1;
	for(int i=n;i>=0;i--) res+=xx*(db)a[i],xx=xx*x;
//	cout<<x<<" "<<res<<endl;
	return res;
}
db sA() {
	db t,x,ans=-0x3f3f3f3f,X,k,Xans;
	for(int i=1;i<=100;i++) {
		t=100,k=0.999;
		x=(l+r)/2;
		while(t>1e-14) {
			db nx=x+t*(Rand()*2.0-1.0);
			if(nx>r) nx=r;
			if(nx<l) nx=l;
			db nres=calc(nx);
			if(nres>ans) {
				ans=nres;
				x=nx;
				Xans=nx;
			}else{
				if(exp((nres-ans)/t)*RAND_MAX>rand()) x=nx;	
			}			
			t=t*k;

		}
	}
	return Xans;
}
int main(){
	srand(time(0));
	n=read();
	scanf("%lf%lf",&l,&r);
	for(int i=1;i<=n+1;i++) scanf("%lf",&a[i-1]);//a[i-1]=read();
	printf("%.8lf",sA());
	return 0;
}

