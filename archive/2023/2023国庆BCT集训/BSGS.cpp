#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("aminusb.in","r",stdin);
	freopen("aminusb.out","w",stdout);
}
int p,b,n;
map<int,int>f;
int ksm(int a,int m){
	if(m==0) return 1;
	if(m==1) return a;
	int s=ksm(a,m/2)%p;
	s=s*s%p;
	if(m%2==1) s=s*a%p;
	return s%p;
}
signed main(){

	return 0;
}

