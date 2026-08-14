#include <bits/stdc++.h>
#define int long long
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
	freopen("somoku.in","r",stdin);
	freopen("somoku.out","w",stdout);
}
int tong[100];
const int mod=998244353;
int pw(int x) {
	return (x%mod)*(x%mod)%mod;
}

void work() {
	int n=read(),m=read();int res=0;
	n%=mod;
	if(m==1) {
		cout<<(n*(n-1)%mod*2%mod)<<"\n";
	}else {
		cout<<pw(2*n%mod*n%mod-2*n%mod+mod)<<"\n";
	}
}
signed main(){
	fil();
	int T=read();
	while (T--)work();
	return 0;
}
