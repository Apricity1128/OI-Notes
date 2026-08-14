#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+100;
int read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
void file(){
	freopen("vine.in","r",stdin);
	freopen("vine.out","w",stdout);
}
const int mod=1e9+7;
int ksm(int a,int b) {
	if(b==1) return a%mod;
	if(b==0) return 1;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
signed main(){
	file();
	int T;
	cin>>T;
while(T--) {
	int n=read(),m=read();
	if(n==1) printf("%d\n",2);
	else {
		n--;
		printf("%lld\n",(((n*n%mod)+(5*n%mod)%mod+2)%mod));	
	}
}
	return 0;
}

