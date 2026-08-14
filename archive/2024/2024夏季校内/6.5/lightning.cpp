#include <bits/stdc++.h>
#define ll long long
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
}int n;

//p=\max (a[j]-\sqrt(j-i))-a[i]
const int N=5e5+50;
int a[N];
#define db double
db f[N];
void work(int l,int r,int nl,int nr,int ty) {
	db val=-1.2e9;
	int pos=0;
	int mid=l+r>>1;
	for(int i=nl;i<=min(nr,mid);i++) {
		db x=fabs(double(a[i])+sqrt(abs(mid-i)));
		if(x>=val) {
			val=x;pos=i;
		}
	}
	f[mid]=max(f[mid],val);
	if(l==r) return ;
	work(l,mid,nl,pos,ty);
	work(mid+1,r,pos,nr,ty);
	return ;
}
int main(){
	//fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	work(1,n,1,n,1);
	reverse(a+1,a+1+n);
	reverse(f+1,f+1+n); 
	work(1,n,1,n,1);
	reverse(f+1,f+1+n);reverse(a+1,a+1+n);
	for(int i=1;i<=n;i++) {
		printf("%d\n",(int)ceil(f[i])-a[i]);
	}
	return 0; 
}
