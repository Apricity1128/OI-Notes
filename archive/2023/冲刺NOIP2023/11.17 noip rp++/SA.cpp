#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define db double 
db Rand() {
	return (db)rand()/(RAND_MAX*1.0);
}
db a[100];
int n;
db l,r;
db calc(db x){
	db res=0,xx=1;
	for(int i=n;i>=0;i--) res+=xx*(db)a[i],xx=xx*x;
	return res;
}
db delta=0.997;
db SA() {
	db t,x,ans=-1e9,X,k,Xans;
	while((db)clock()/CLOCKS_PER_SEC<0.997){
		t=100;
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
			} else if(exp((nres-ans)/t)*RAND_MAX>rand()) x=nx;
			t=t*delta;
		}
	}
	return Xans;
}
int main() {
	srand(time(0));
	n=read();
	cin>>l>>r;
	for(int i=1;i<=n+1;i++) cin>>a[i-1];
	printf("%.8lf",SA());
	return 0;
}

