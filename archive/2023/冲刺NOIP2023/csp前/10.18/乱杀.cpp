#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
#define db double
const int N=1e5+500;
db t[N],x[N]; 
bool bh(db l,db r,db k){
	return (l<=k&&k<=r);
}
int n;
bool check(db v) {
	db l=0,r=0;
	for(int i=1;i<=n;i++) {
		db dt=t[i]-t[i-1];
		db s=dt*v;
		db nl=l-s,nr=r+s;
		db nL=x[i-1]-s,nR=x[i-1]+s;
		if(!bh(nl,nr,x[i])&&!bh(nL,nR,x[i])) return 0;
		else if(bh(nl,nr,x[i])&&!bh(nL,nR,x[i])) {
			l=nL,r=nR;
		}else if(!bh(nl,nr,x[i])&&bh(nL,nR,x[i])) {
			l=nl,r=nr;
		}else{
			l=min(nl,nL),r=max(nr,nR);
		}
	}
	return 1;
}
int main(){
	//fil();
	n=read();
	for(int i=1;i<=n;i++) {
		t[i]=read(),x[i]=read();
	}
	db l=0,r=1e9,mid=0,ans;
	while(l<=r) {
		mid=(l+r)/2.00;
		if(check(mid)) {
			r=mid-(1e-10);
			ans=mid;
		}else{
			l=mid+(1e-10);
		}
	}
	printf("%.10lf",ans);
	return 0;
}

