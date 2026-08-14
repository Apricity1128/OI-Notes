#include<bits/stdc++.h>
#define int long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
const int mod=19260817;
int ksm(int a,int b){
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s;
}
signed main() {
	//fil();
	char c=getchar();int a=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) a=(a*10)%mod+(c^48),c=getchar();	
	a%=mod;
	c=getchar();int b=0;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) b=(b*10)%mod+(c^48),c=getchar();
	b%=mod;
	if(b==0) {
cout<<"Angry!";return 0;}
	cout<<(ksm(b,mod-2)%mod*a)%mod<<endl;
	return 0;
}

