#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;

void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int mod=10007;
int ksm(int a,int b) {
	a=a%mod;
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=((h*10%mod)+(c^48))%mod,c=getchar();
	return h*tag;
}
signed main(){
//	fil();
	int n=read();
	int _2=ksm(2,mod-2)%mod,_6=ksm(6,mod-2)%mod;
	cout<<_2*(n*(n+1)%mod*(2*n+1)%mod*_6%mod+n*(n+1)%mod*_2%mod)%mod;
	return 0;
}

