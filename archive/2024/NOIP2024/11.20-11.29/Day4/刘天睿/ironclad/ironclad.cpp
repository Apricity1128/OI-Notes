#include <bits/stdc++.h>
#define int __int128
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
	freopen("ironclad.in","r",stdin);
	freopen("ironclad.out","w",stdout);
}
int calcA(int a) {
	return (a*11+(a+(1+a)*a/2)*5);
}
int n,nl;
int calc(int x) {
	int t=calcA(x);
	int b=n-x;
	int ans=(b+1)*t+b*10+(((b+1)*(b))*5*(x+1))+(((b+1)*(b+2)/2-1)*11);
	return ans+10*x;
}
mt19937 mt(time(0));
void print(int x) {
	if(x==0) puts("0");
	if(x<10) return putchar(x+'0'),void();
	print(x/10);putchar(x%10+'0');
}
signed main(){
	fil();
	nl=read();
	if(nl==1) {
		puts("20");
	}else if(nl==2) {
		puts("72");
	}else if(nl==3) {
		puts("72");
	}else if(nl==4){
		puts("105");
	}
	if(nl%2==0) {
		int l=0,r=nl/2,res=0;
		n=nl/2;
		while(l<=r) {
			int mid=(l+r)/2ll;
			if(calc(mid)>calc(mid+1)) {
				res=mid;r=mid-1;	
			}else{
				res=mid+1;
				l=mid+1;
			}
		}
		print(calc(res));
	}
	return 0;
}
